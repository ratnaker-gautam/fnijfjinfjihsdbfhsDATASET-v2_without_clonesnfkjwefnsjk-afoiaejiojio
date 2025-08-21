//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include <time.h>

#define MAX_TEMP_HISTORY 100
#define TEMP_HISTORY_INTERVAL_SEC 5

// Struct to hold temperature data
typedef struct {
    int temp;
    time_t timestamp;
} TempData;

// Function to print temperature data
void print_temp_data(TempData *data, int count) {
    printf("Temperature History (%d entries):\n", count);
    for (int i = 0; i < count; i++) {
        printf("%d°C at %s\n", data[i].temp, ctime(&data[i].timestamp));
    }
}

// Function to get current temperature in Celsius
int get_current_temp() {
    FILE *fp;
    char line[100];
    int temp = 0;

    fp = popen("vcgencmd measure_temp", "r");
    if (fp!= NULL) {
        fgets(line, sizeof(line), fp);
        pclose(fp);

        sscanf(line, "temp=%d.%d", &temp, &temp);
        temp /= 1000; // Convert from millidegrees to degrees
    }

    return temp;
}

// Function to store temperature data
void store_temp_data(TempData *data, int *index, int temp) {
    time_t now = time(NULL);

    if (*index >= MAX_TEMP_HISTORY) {
        *index = 0;
    }

    data[*index].temp = temp;
    data[*index].timestamp = now;

    (*index)++;
}

// Function to get average temperature over interval
int get_avg_temp(TempData *data, int start_index, int end_index) {
    int sum = 0;

    for (int i = start_index; i <= end_index; i++) {
        sum += data[i].temp;
    }

    return sum / (end_index - start_index + 1);
}

int main() {
    int temp_history_index = 0;
    TempData temp_history[MAX_TEMP_HISTORY];

    // Initialize temperature history with dummy data
    for (int i = 0; i < MAX_TEMP_HISTORY; i++) {
        temp_history[i].temp = 0;
        temp_history[i].timestamp = 0;
    }

    // Main loop
    while (1) {
        int current_temp = get_current_temp();

        // Store current temperature in history
        store_temp_data(temp_history, &temp_history_index, current_temp);

        // Print temperature history every 5 seconds
        if (temp_history_index >= 2 && (temp_history[temp_history_index - 1].timestamp - temp_history[temp_history_index - 2].timestamp) >= TEMP_HISTORY_INTERVAL_SEC) {
            print_temp_data(temp_history, temp_history_index);
        }

        // Calculate average temperature over last 5 seconds
        if (temp_history_index >= 5) {
            int avg_temp = get_avg_temp(temp_history, temp_history_index - 5, temp_history_index - 1);
            printf("Average temperature over last 5 seconds: %d°C\n", avg_temp);
        }

        sleep(1);
    }

    return 0;
}