//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_TEMP 100
#define MIN_TEMP -50
#define TEMP_CHECK_INTERVAL 2 // in seconds

// Function to simulate the reading of temperature
float read_temperature() {
    // Generate a random temperature between MIN_TEMP and MAX_TEMP
    return ((float)rand() / (float)(RAND_MAX)) * (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
}

// State representation for clarity
typedef enum { NORMAL, HIGH, CRITICAL } TempState;

// Function to evaluate the state of temperature
TempState evaluate_temperature(float temp) {
    if (temp < 0) {
        printf("Warning: Temperature below freezing! [%0.2f °C]\n", temp);
        return CRITICAL;
    } else if (temp > 37) {
        printf("Caution: Temperature higher than normal! [%0.2f °C]\n", temp);
        return HIGH;
    } else {
        printf("All systems nominal. Temperature is safe. [%0.2f °C]\n", temp);
        return NORMAL;
    }
}

// A riddle for alert notifications
void riddle_alert(TempState state) {
    if (state == HIGH) {
        printf("I am a guardian, watching the gleam,\n"
               "Rising numbers, a tempestuous dream.\n"
               "When I am high, mind the heat!\n"
               "Control the furnace, lest you face defeat.\n");
    } else if (state == CRITICAL) {
        printf("I whisper warnings in the frozen land,\n"
               "When temperatures plunge, take heed, take a stand.\n"
               "A life at stake, I cry and beseech,\n"
               "To warm the soul, hear my icy speech!\n");
    }
}

// The pivotal monitor function
void temperature_monitor() {
    float current_temp;
    TempState current_state;

    // Seed the random generator
    srand(time(NULL));

    printf("Temperature Monitoring System Initialized.\n");
    printf("Monitoring temperatures every %d seconds...\n", TEMP_CHECK_INTERVAL);

    while (1) {
        current_temp = read_temperature();
        current_state = evaluate_temperature(current_temp);
        
        if (current_state != NORMAL) {
            riddle_alert(current_state);
        }
        
        sleep(TEMP_CHECK_INTERVAL);
    }
}

int main() {
    temperature_monitor();
    return 0;
}