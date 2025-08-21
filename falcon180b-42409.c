//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define MAX_TEMP_HISTORY 10

// Function to read temperature from sensor
float read_temperature() {
    float temperature = 0;
    // Code to read temperature from sensor
    return temperature;
}

// Function to print temperature history
void print_temperature_history(float temp_history[MAX_TEMP_HISTORY], int history_size) {
    printf("Temperature History:\n");
    for (int i = 0; i < history_size; i++) {
        printf("%.2f \t", temp_history[i]);
    }
    printf("\n");
}

// Function to save temperature to history array
void save_temperature_to_history(float temp_history[MAX_TEMP_HISTORY], int *history_size) {
    float temperature = read_temperature();
    if (*history_size >= MAX_TEMP_HISTORY) {
        temp_history[*history_size - 1] = temperature;
    } else {
        temp_history[*history_size] = temperature;
        (*history_size)++;
    }
}

// Function to check if temperature is within safe range
int is_temperature_safe(float temperature) {
    if (temperature >= -20 && temperature <= 60) {
        return TRUE;
    } else {
        return FALSE;
    }
}

int main() {
    float temp_history[MAX_TEMP_HISTORY] = {0};
    int history_size = 0;
    float current_temperature = 0;

    while (TRUE) {
        current_temperature = read_temperature();
        if (is_temperature_safe(current_temperature)) {
            save_temperature_to_history(temp_history, &history_size);
            printf("Current temperature: %.2f\n", current_temperature);
        } else {
            printf("Temperature out of safe range: %.2f\n", current_temperature);
        }
        sleep(5); // Wait for 5 seconds before checking temperature again
    }

    return 0;
}