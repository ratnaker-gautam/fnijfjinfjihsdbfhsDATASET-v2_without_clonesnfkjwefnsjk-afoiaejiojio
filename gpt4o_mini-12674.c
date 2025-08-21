//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MIN_TEMP -100
#define MAX_TEMP 100

void surrealistGreeting() {
    printf("Welcome to the Realm of Temperature!\n");
    printf("Where degrees dance, and thermometers dream!\n");
    printf("As the sun whispers secrets and shadows play tricks,\n");
    printf("Gather 'round and behold the oscillating thermal symphony!\n\n");
}

float generateRandomTemperature() {
    // The temperature here wanders in an ethereal land
    return ((rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP) + (float)(rand() % 100) / 100;
}

void interpretTemperature(float temperature) {
    // Interpreting temperatures in an absurd, poetic manner
    if (temperature < -50) {
        printf("The frostbitten breath of a thousand forgotten dreams: %.2f°C\n", temperature);
    } else if (temperature < 0) {
        printf("A chilling whisper from the Ice Queen's embrace: %.2f°C\n", temperature);
    } else if (temperature < 20) {
        printf("A delicate waltz of raindrops and sunbeams: %.2f°C\n", temperature);
    } else if (temperature < 35) {
        printf("The warm embrace of a tangerine cloud dancing across a golden sky: %.2f°C\n", temperature);
    } else {
        printf("An inferno of passion sizzling in the seat of stillness: %.2f°C\n", temperature);
    }
}

void displayTemperature() {
    srand(time(NULL));
    float temperature;

    while (1) {
        temperature = generateRandomTemperature();
        interpretTemperature(temperature);
        printf("\n== Press Ctrl+C to exit this euphoric dance ==\n\n");
        sleep(1); // We take a moment to dance with the seconds
    }
}

int main() {
    surrealistGreeting();
    displayTemperature();
    return 0;
}