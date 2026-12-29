#include "qosa_def.h"
#include "qosa_sys.h"
#include "qosa_log.h"
#include "qosa_gpio.h"

#include "unirtos_app_init_registry.h"

#define QOS_LOG_TAG    LOG_TAG_DEMO

#define UniRTOS_LED_DEMO_TASK_STACK_SIZE 1024  // Task stack size 1KB
#define UniRTOS_LED_DEMO_TASK_PRIO QOSA_PRIORITY_NORMAL // Normal priority
static qosa_task_t g_quec_led_demo_task = QOSA_NULL;
#define LED_PIN_NUM QOSA_GPIO_51

static qosa_uint8_t unir_led_init(void)
{
    // Initialize the LED GPIO pin as output, with pull-up and default level low (LED off)
    if (qosa_gpio_init(LED_PIN_NUM, QOSA_GPIO_DIRECTION_OUTPUT, QOSA_GPIO_PULL_UP, QOSA_GPIO_LEVEL_LOW) != QOSA_GPIO_SUCCESS)
    {
        QLOGD("[led]]Failed to initialize LED GPIO");
        return 1; // Return 1 on failure
    }
    QLOGI("[led]]LED GPIO initialized successfully, pin_num: %d, gpio_num: %d, level: %d", LED_PIN_NUM, LED_PIN_NUM, QOSA_GPIO_LEVEL_LOW);
    return 0;
}

static qosa_uint8_t unir_led_set(qosa_gpio_level_e gpio_level)
{ 
    if(qosa_gpio_set_level(LED_PIN_NUM, gpio_level) != QOSA_GPIO_SUCCESS)
    {
        QLOGD("[led]]Failed to set LED GPIO level");
        return 1; // Return 1 on failure
    }
    return 0;
}

static void unir_led_demo_process(void *ctx)
{
    unir_led_init();
    while (1)
    {
        unir_led_set(QOSA_GPIO_LEVEL_HIGH);
        QLOGI("[led]]LED ON");
        qosa_task_sleep_ms(1000);
        unir_led_set(QOSA_GPIO_LEVEL_LOW);
        QLOGI("[led]]LED OFF");
        qosa_task_sleep_ms(1000);
    }
    
}

void unir_led_demo_init(void)
{
    // Log the entry of the LED Demo initialization
    QLOGV("[led]]enter LED DEMO !!!");

    // Create a task for the LED Demo using qosa_task_create, with specified stack size, priority, name, and entry function
    if (g_quec_led_demo_task == QOSA_NULL) // Check if the LED Demo task has already been created
    {       
        
        qosa_task_create(
            &g_quec_led_demo_task,
            UniRTOS_LED_DEMO_TASK_STACK_SIZE,     // Task stack size
            UniRTOS_LED_DEMO_TASK_PRIO,           // Task priority
            "led_demo",                           // Task name
            unir_led_demo_process,                // Task entry function
            QOSA_NULL                             // Task context (not used in this case
        );
    }
}

UNIRTOS_APP_EXPORT(700, "led_demo", unir_led_demo_init);
