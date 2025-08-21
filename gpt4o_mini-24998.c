//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAXIMUM 100
#define MINIMUM -30

typedef struct {
    float temperature;
} TemperatureMonitor;

void displayTemperature(float temp) {
    if (temp < MINIMUM || temp > MAXIMUM) {
        printf("Warning: Extreme temperature detected: %.2f°C!\n", temp);
    } else if (temp < 0) {
        printf("Current Temperature: %.2f°C - It's cold! ❄️\n", temp);
    } else if (temp > 30) {
        printf("Current Temperature: %.2f°C - It's hot! ☀️\n", temp);
    } else {
        printf("Current Temperature: %.2f°C - Just right! 😊\n", temp);
    }
}

float generateRandomTemperature() {
    return ((float)rand()/(float)(RAND_MAX)) * (MAXIMUM - MINIMUM) + MINIMUM;
}

void analyzeTemperature(float temp) {
    if (temp < 0) {
        printf("Temperature is below freezing point.\n");
    } else if (temp >= 0 && temp <= 30) {
        printf("Temperature is in a comfortable range.\n");
    } else {
        printf("Temperature is above comfortable range. Stay hydrated!\n");
    }
}

void runTemperatureMonitor() {
    TemperatureMonitor monitor;
    srand(time(0));
    
    while (1) {
        monitor.temperature = generateRandomTemperature();
        
        printf("-----------------------------\n");
        displayTemperature(monitor.temperature);
        analyzeTemperature(monitor.temperature);
        printf("-----------------------------\n\n");

        sleep(2);
    }
}

int main() {
    printf("Starting Temperature Monitor...\n");
    runTemperatureMonitor();
    return 0;
}