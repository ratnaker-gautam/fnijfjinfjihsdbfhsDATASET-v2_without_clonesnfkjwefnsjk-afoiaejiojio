//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2

// define the temperature ranges
#define HOT 80
#define WARM 60
#define COOL 40
#define COLD 20

int main() {
    int weather = SUNNY; // initialize the weather condition
    int temperature = HOT; // initialize the temperature

    printf("Welcome to the weather simulation!\n");

    while (1) {
        // simulate the weather change
        if (weather == SUNNY) {
            if (temperature == HOT) {
                weather = CLOUDY;
            } else if (temperature == WARM) {
                weather = RAINY;
            } else {
                weather = SUNNY;
            }
        } else if (weather == CLOUDY) {
            if (temperature == WARM || temperature == HOT) {
                weather = RAINY;
            } else {
                weather = SUNNY;
            }
        } else if (weather == RAINY) {
            if (temperature == COOL || temperature == COLD) {
                weather = CLOUDY;
            } else {
                weather = SUNNY;
            }
        }

        // simulate the temperature change
        if (temperature == HOT) {
            if (weather == SUNNY) {
                temperature = HOT;
            } else if (weather == CLOUDY) {
                temperature = WARM;
            } else {
                temperature = COOL;
            }
        } else if (temperature == WARM) {
            if (weather == SUNNY) {
                temperature = HOT;
            } else if (weather == CLOUDY) {
                temperature = WARM;
            } else {
                temperature = COOL;
            }
        } else if (temperature == COOL) {
            if (weather == SUNNY) {
                temperature = WARM;
            } else if (weather == CLOUDY) {
                temperature = COOL;
            } else {
                temperature = COLD;
            }
        } else if (temperature == COLD) {
            if (weather == SUNNY) {
                temperature = COOL;
            } else if (weather == CLOUDY) {
                temperature = COOL;
            } else {
                temperature = COLD;
            }
        }

        // print the current weather and temperature
        if (weather == SUNNY) {
            printf("The weather is sunny and the temperature is %d degrees.\n", temperature);
        } else if (weather == CLOUDY) {
            printf("The weather is cloudy and the temperature is %d degrees.\n", temperature);
        } else if (weather == RAINY) {
            printf("The weather is rainy and the temperature is %d degrees.\n", temperature);
        }

        printf("Press enter to simulate the next hour.\n");
        fflush(stdin);
        getchar();
    }

    return 0;
}