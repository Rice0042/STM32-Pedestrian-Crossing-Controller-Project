/*
 * controller.c
 * RTOS application: traffic state machine, button requests, timer, threads, and mutex.
 * Educational STM32F407 Discovery / RTX5 project.
 */

#include "controller.h"
#include "cmsis_os2.h"

/* Thread flags are tiny messages that wake sleeping tasks. */
#define FLAG_BUTTON  (1UL << 0)
#define FLAG_TIMER   (1UL << 1)
#define FLAG_OUTPUT  (1UL << 0)

/* All durations are in milliseconds; adjust for classroom demos. */
#define TIMER_MS       100U
#define GREEN_MIN_MS  5000U
#define YELLOW_MS     2000U
#define WALK_MS       5000U
#define CLEAR_MS      2000U
#define DEBOUNCE_MS    200U

/* Kept non-static for easy inspection in the Keil Watch window.
   Tasks must still acquire state_mutex before accessing it. */
/* The shared notebook. Both tasks must lock the mutex to read/write it. */
ControllerData g_controller = {LIGHT_GREEN, 0U, 0U, 1U, 0U};

/* RTX5 object handles: lock, two worker tasks, and periodic alarm. */
static osMutexId_t state_mutex;
static osThreadId_t logic_id;
static osThreadId_t output_id;
static osTimerId_t timer_id;

/* RTX5 measures time in ticks; convert human-friendly milliseconds. */
static uint32_t ms_to_ticks(uint32_t ms)
{
    uint64_t n = (uint64_t)ms * osKernelGetTickFreq();
    uint32_t ticks = (uint32_t)((n + 999ULL) / 1000ULL);
    return ticks ? ticks : 1U;
}

/* Alarm clock: notify the logic task, but do not do heavy work here. */
static void timer_callback(void *arg)
{
    (void)arg;
    /* Thread flags can coalesce. Logic uses absolute elapsed ticks. */
    (void)osThreadFlagsSet(logic_id, FLAG_TIMER);
}

/* Change the state, reset its start time, and mark a new version. */
static void change_state(LightState next, uint32_t now)
{
    /* Caller owns state_mutex. */
    g_controller.state = next;
    g_controller.state_started_tick = now;
    g_controller.version++;
}

/* WORKER 1 (the brain): handles requests and chooses the next light. */
static void logic_task(void *arg)
{
    /* Remember the previous accepted press to ignore button bounce. */
    uint32_t last_press = 0U;
    uint8_t have_press = 0U;
    (void)arg;
    osMutexAcquire(state_mutex, osWaitForever);
    g_controller.state_started_tick = osKernelGetTickCount();
    osMutexRelease(state_mutex);

    /* Start the 100 ms repeating alarm after the logic task is ready. */
    if (osTimerStart(timer_id, ms_to_ticks(TIMER_MS)) != osOK)
        Error_Handler();

    for (;;) {
        /* Sleep until the button or timer sends a message. */
        uint32_t flags = osThreadFlagsWait(FLAG_BUTTON | FLAG_TIMER,
                                          osFlagsWaitAny, osWaitForever);
        uint32_t now;
        uint32_t elapsed;
        uint8_t changed = 0U;
        if (flags & osFlagsError) Error_Handler();
        now = osKernelGetTickCount();
        /* Lock the notebook before inspecting or updating shared data. */
        osMutexAcquire(state_mutex, osWaitForever);

        /* A valid button press saves a request for a future crossing. */
        if ((flags & FLAG_BUTTON) &&
            (!have_press || (uint32_t)(now - last_press) >= ms_to_ticks(DEBOUNCE_MS))) {
            g_controller.pedestrian_request = 1U;
            last_press = now;
            have_press = 1U;
        }

        /* Unsigned subtraction handles tick counter wraparound. */
        elapsed = now - g_controller.state_started_tick;
        /* State machine: each light changes only when its rule is met. */
        switch (g_controller.state) {
            case LIGHT_GREEN:
                /* Cars go; only switch after a request AND minimum green time. */
                if (g_controller.pedestrian_request &&
                    elapsed >= ms_to_ticks(GREEN_MIN_MS)) {
                    change_state(LIGHT_YELLOW, now);
                    changed = 1U;
                }
                break;
            case LIGHT_YELLOW:
                /* Yellow lasts two seconds, then pedestrians get WALK. */
                if (elapsed >= ms_to_ticks(YELLOW_MS)) {
                    /* The request being served is consumed here. */
                    g_controller.pedestrian_request = 0U;
                    change_state(LIGHT_WALK, now);
                    changed = 1U;
                }
                break;
            case LIGHT_WALK:
                /* Keep red + blue on while pedestrians cross. */
                if (elapsed >= ms_to_ticks(WALK_MS)) {
                    change_state(LIGHT_CLEAR, now);
                    changed = 1U;
                }
                break;
            case LIGHT_CLEAR:
                /* Keep red on briefly before cars may go again. */
                if (elapsed >= ms_to_ticks(CLEAR_MS)) {
                    change_state(LIGHT_GREEN, now);
                    changed = 1U;
                }
                break;
            default:
                Error_Handler();
        }
        osMutexRelease(state_mutex);
        /* Tell worker 2 to refresh LEDs only when the state changed. */
        if (changed) (void)osThreadFlagsSet(output_id, FLAG_OUTPUT);
    }
}

/* WORKER 2 (the hands): reads the state and updates real LEDs. */
static void output_task(void *arg)
{
    (void)arg;
    for (;;) {
        LightState state;
        uint32_t version;
        uint32_t flags = osThreadFlagsWait(FLAG_OUTPUT, osFlagsWaitAny,
                                           osWaitForever);
        if (flags & osFlagsError) Error_Handler();
        osMutexAcquire(state_mutex, osWaitForever);
        state = g_controller.state;
        version = g_controller.version;
        osMutexRelease(state_mutex);

        /* Do the GPIO work outside the mutex to keep the lock brief. */
        Board_Display(state);

        osMutexAcquire(state_mutex, osWaitForever);
        /* Record which state update was actually sent to the LEDs. */
        g_controller.displayed_version = version;
        osMutexRelease(state_mutex);
    }
}

/* Create the lock, timer, and tasks before osKernelStart() runs. */
void Controller_Start(void)
{
    const osMutexAttr_t mutex_attr = {
        .name = "traffic_mutex",
        /* Priority inheritance helps reduce priority inversion. */
        .attr_bits = osMutexPrioInherit
    };
    const osThreadAttr_t logic_attr = {
        .name = "TrafficLogic", .stack_size = 1024U,
        .priority = osPriorityAboveNormal
    };
    const osThreadAttr_t output_attr = {
        .name = "LEDOutput", .stack_size = 1024U,
        .priority = osPriorityNormal
    };
    state_mutex = osMutexNew(&mutex_attr);
    if (!state_mutex) Error_Handler();
    timer_id = osTimerNew(timer_callback, osTimerPeriodic, NULL, NULL);
    if (!timer_id) Error_Handler();
    output_id = osThreadNew(output_task, NULL, &output_attr);
    logic_id = osThreadNew(logic_task, NULL, &logic_attr);
    if (!output_id || !logic_id) Error_Handler();
}

/* Called from interrupt context: signal the logic task, never block. */
void Controller_ButtonISR(void)
{
    /* No mutex or blocking call inside an interrupt. */
    if (logic_id != NULL)
        (void)osThreadFlagsSet(logic_id, FLAG_BUTTON);
}
