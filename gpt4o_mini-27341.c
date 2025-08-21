//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_TEMP 100
#define MIN_TEMP -20
#define SAMPLE_SIZE 10
#define WARNING_THRESHOLD 75

float temperature_data[SAMPLE_SIZE] = {0};
int index = 0;
bool monitoring = true;

// Function to simulate reading temperature
float read_temperature() {
    float temp_variation = ((float)rand() / (float)RAND_MAX) * 10 - 5; // Range -5 to +5
    float base_temp = 25.0; // Base temperature
    return base_temp + temp_variation;
}

// Function to monitor temperature and store it in an array
void* monitor_temperature(void* arg) {
    while (monitoring) {
        float new_temp = read_temperature();
        temperature_data[index] = new_temp;
        index = (index + 1) % SAMPLE_SIZE;

        if (new_temp > WARNING_THRESHOLD) {
            printf("Warning: High temperature detected! Current Temp: %.2f°C\n", new_temp);
        }

        printf("Current Temperature: %.2f°C\n", new_temp);
        sleep(2); // Wait for 2 seconds before reading the next temperature
    }
    return NULL;
}

// Function to calculate average temperature
float calculate_average() {
    float sum = 0.0;
    for (int i = 0; i < SAMPLE_SIZE; i++) {
        sum += temperature_data[i];
    }
    return sum / SAMPLE_SIZE;
}

// Function to display the recorded temperature data
void display_temperature_data() {
    printf("\nRecorded Temperature Data:\n");
    for (int i = 0; i < SAMPLE_SIZE; i++) {
        printf("Data Point %d: %.2f°C\n", i + 1, temperature_data[i]);
    }
    printf("Average Temperature: %.2f°C\n", calculate_average());
}

int main() {
    srand(time(NULL)); // Initialize random seed based on current time
    pthread_t tid;

    // Start the temperature monitoring thread
    pthread_create(&tid, NULL, monitor_temperature, NULL);
    
    // Main loop to capture user commands
    char command[10];
    while (true) {
        printf("\nEnter 'stats' to see temperature statistics, 'quit' to exit: ");
        scanf("%s", command);

        if (strcmp(command, "stats") == 0) {
            display_temperature_data();
        } else if (strcmp(command, "quit") == 0) {
            printf("Stopping temperature monitoring...\n");
            monitoring = false;
            break;
        } else {
            printf("Invalid command! Try again.\n");
        }
    }

    // Wait for the monitoring thread to finish
    pthread_join(tid, NULL);
    printf("Temperature monitoring ended. Goodbye!\n");

    return 0;
}