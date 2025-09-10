#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"   // needed for runtime stats timing

#define STATS_BUFFER_SIZE 1024

// Example tasks
void task_one(void *pvParameters) {
    while (1) {
        printf("Task One running...\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void task_two(void *pvParameters) {
    while (1) {
        printf("Task Two running...\n");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void app_main(void) {
    // Create tasks
    xTaskCreate(task_one, "Task1", 2048, NULL, 1, NULL);
    xTaskCreate(task_two, "Task2", 2048, NULL, 1, NULL);

    char buffer[STATS_BUFFER_SIZE];

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(5000));

        // Task list: Name | State | Prio | Stack | Num
        vTaskList(buffer);
        printf("=== Task List ===\n");
        printf("Name\tState\tPrio\tStack\tNum\n");
        printf("%s\n", buffer);

        // Run-time stats: Name | Time | Percentage
        vTaskGetRunTimeStats(buffer);
        printf("=== Runtime Stats ===\n");
        printf("Name\tTime\tPercentage\n");
        printf("%s\n", buffer);
    }
}
