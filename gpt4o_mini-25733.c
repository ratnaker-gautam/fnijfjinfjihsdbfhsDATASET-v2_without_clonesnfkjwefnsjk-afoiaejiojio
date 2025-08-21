//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MIN_TEMP 15
#define MAX_TEMP 30

struct Temperature {
    float current;
    float last;
};

void loveLetter(struct Temperature temp) {
    if (temp.current < MIN_TEMP) {
        printf("Oh sweet temperature, you are but a gentle whisper, chilly and delicate. My heart longs for warmth!\n");
    } else if (temp.current >= MIN_TEMP && temp.current <= MAX_TEMP) {
        printf("Ah, the perfect embrace! Your warmth wraps around me, my sweet temperature, igniting a soft, tender fire within.\n");
    } else {
        printf("Alas! You have soared to a height beyond my affection, my dear temperature! You must come back down and cool my passion.\n");
    }
}

void displayCurrentTemperature(struct Temperature *temp) {
    printf("Current temperature: %.2f°C\n", temp->current);
    temp->last = temp->current; // Store the last temperature
}

float generateRandomTemperature() {
    return ((float)(rand() % (MAX_TEMP + 5 - MIN_TEMP) + MIN_TEMP)); // Range from 15 to 30 + 5
}

int main() {
    struct Temperature temp = {0, 0};
    time_t t;

    srand((unsigned) time(&t)); // Initialize random seed

    printf("My Dearest Temperature Monitor,\n");
    printf("As the sun rises and sets, my heart beats with the rhythm of nature's kiss upon us.\n\n");
    
    while (1) {
        temp.current = generateRandomTemperature(); // Simulate temperature reading

        // Show the current temperature
        displayCurrentTemperature(&temp);

        // Express feelings towards the temperature
        loveLetter(temp);

        // Sleep for a moment to rest, like a warm hug after a loving touch.
        printf("Taking a moment to relish in your warmth...\n");
        sleep(3);
        printf("\n");
        
        // Continue this dance of temperature and feelings
    }

    return 0;
}