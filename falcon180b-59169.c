//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 100 // Maximum temperature value
#define MIN_TEMP -10 // Minimum temperature value
#define TEMP_RANGE (MAX_TEMP - MIN_TEMP) // Temperature range
#define TEMP_STEP (TEMP_RANGE / 10) // Temperature step

// Function to print temperature chart
void print_chart(int temperature) {
    int temp_step = TEMP_STEP;
    int temp_count = 0;

    for (int i = 0; i < 10; i++) {
        printf(" ");
    }

    printf(" ");
    printf(" ");
    printf(" ");
    printf(" ");
    printf(" ");
    printf(" ");
    printf(" ");

    for (int i = 0; i < 10; i++) {
        if (temperature >= i * temp_step && temperature < (i + 1) * temp_step) {
            printf("*");
        } else {
            printf("-");
        }
    }

    printf("\n");
}

// Function to monitor temperature
void monitor_temperature(int *temperature) {
    srand(time(NULL));
    int temp_diff = rand() % (TEMP_RANGE / 2) - (TEMP_RANGE / 4);

    if (*temperature + temp_diff < MIN_TEMP) {
        *temperature = MIN_TEMP;
    } else if (*temperature + temp_diff > MAX_TEMP) {
        *temperature = MAX_TEMP;
    } else {
        *temperature += temp_diff;
    }

    printf("Current temperature: %d\n", *temperature);
    print_chart(*temperature);
}

int main() {
    int temperature = rand() % (TEMP_RANGE / 2) + MIN_TEMP; // Initialize temperature

    while (1) {
        monitor_temperature(&temperature);
        sleep(1);
    }

    return 0;
}