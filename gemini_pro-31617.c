//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: artistic
// A symphony of temperature, a dance of colors and numbers

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// A canvas of colors, each hue a whisper of temperature
const char *colors[] = {
    "\033[31m", // Crimson for the heat of summer
    "\033[33m", // Amber for the warmth of autumn
    "\033[32m", // Emerald for the freshness of spring
    "\033[36m", // Azure for the chill of winter
    "\033[0m"   // Reset color
};

// The stage where temperature blooms into an ethereal dance
void displayTemperature(float temperature) {
    // Curtains rise, the stage is set, ready for the performance
    printf("Behold, the symphony of temperature:\n\n");
    const int numColors = sizeof(colors) / sizeof(colors[0]);
    float colorInterval = 100.0 / numColors;
    int colorIndex = (int) (temperature / colorInterval);

    // The temperature, a ballerina in motion, gracefully twirls
    printf("Current Temperature: ");
    printf(colors[colorIndex % numColors]);
    printf("%0.1f°C", temperature);
    printf("\033[0m\n");

    // The colors, like a harmonious choir, sing of the temperature's journey
    int i;
    for (i = 0; i < numColors; i++) {
        printf("    %s", colors[i]);
        float minTemp = i * colorInterval;
        float maxTemp = (i + 1) * colorInterval;
        printf("[%0.1f°C - %0.1f°C]", minTemp, maxTemp);
    }
    printf("\033[0m\n\n");
    
    // The curtains fall, the performance ends, leaving a lingering note
    printf("The symphony concludes, the temperature's tale told.\n");
}

// A symphony of time, an orchestra of randomness
float generateRandomTemperature() {
    srand(time(NULL));
    float minTemp = -10.0;
    float maxTemp = 50.0;
    return minTemp + ((float) rand() / RAND_MAX) * (maxTemp - minTemp);
}

// The conductor's baton, setting the tempo of the temperature dance
int main() {
    // The symphony begins, the temperature's journey unfolds
    printf("\n**Temperature Monitor**\n\n");
    int loopCount = 10;
    int i;
    for (i = 1; i <= loopCount; i++) {
        float temperature = generateRandomTemperature();
        printf("Measurement %d:\n", i);
        displayTemperature(temperature);
        printf("\n");
    }
    return 0;
}