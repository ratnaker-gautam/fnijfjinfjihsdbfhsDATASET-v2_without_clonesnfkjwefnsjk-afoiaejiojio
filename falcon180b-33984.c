//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TEMP_MIN 25
#define TEMP_MAX 35

#define TEMP_LOW 30
#define TEMP_HIGH 32

#define TEMP_CRITICAL 34

int main() {
    int temperature = 0;
    int temperature_history[10] = {0};
    int i = 0;
    int temp_min = TEMP_MIN;
    int temp_max = TEMP_MAX;
    int temp_low = TEMP_LOW;
    int temp_high = TEMP_HIGH;
    int temp_critical = TEMP_CRITICAL;

    srand(time(NULL));

    while(1) {
        temperature = rand() % (temp_max - temp_min + 1) + temp_min;
        printf("Current temperature: %d\n", temperature);

        if(temperature < temp_low) {
            printf("Temperature is too low!\n");
        } else if(temperature > temp_high) {
            printf("Temperature is too high!\n");
        } else if(temperature == temp_critical) {
            printf("Critical temperature reached!\n");
        }

        temperature_history[i] = temperature;
        i++;
        if(i == 10) {
            i = 0;
        }

        int average = 0;
        for(int j = 0; j < 10; j++) {
            average += temperature_history[j];
        }
        average /= 10;

        if(average < temp_min) {
            printf("Average temperature is too low!\n");
        } else if(average > temp_max) {
            printf("Average temperature is too high!\n");
        }

        sleep(1);
    }

    return 0;
}