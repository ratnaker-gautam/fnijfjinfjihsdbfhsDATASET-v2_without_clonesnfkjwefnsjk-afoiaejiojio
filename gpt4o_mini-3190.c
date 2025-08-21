//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define a structure for our romantic Weather
typedef struct {
    char description[100];
    float temperature;  // in Celsius
    float humidity;     // in percentage
} Weather;

// Function to generate a random float between two values
float random_float(float min, float max) {
    return min + ((float)rand() / RAND_MAX) * (max - min);
}

// Function to create a romantic weather description
void create_romantic_weather(Weather *weather) {
    const char *descriptions[] = {
        "a gentle breeze whispers sweet nothings",
        "the sun kisses the horizon with fiery passion",
        "soft raindrops dance on the petals of blooming flowers",
        "a beautiful sunset paints the sky with love",
        "mysterious fog wraps the world in a lover's embrace",
        "snowflakes fall like delicate kisses from the sky",
    };
    
    int index = rand() % (sizeof(descriptions) / sizeof(descriptions[0]));
    strcpy(weather->description, descriptions[index]);
    weather->temperature = random_float(-10, 35); // Random temperature
    weather->humidity = random_float(0, 100);     // Random humidity
}

// Function to display the weather romantically
void display_weather(const Weather *weather) {
    printf("Ah, on this day, the weather speaks a language of the heart:\n");
    printf("It's %s, with a tender temperature of %.2f°C,\n", weather->description, weather->temperature);
    printf("The air is filled with a romantic humidity of %.2f%%, embracing you like a warm hug.\n\n", weather->humidity);
}

int main() {
    srand(time(NULL)); // Init random seed using current time
    Weather todayWeather;

    // Create and display romantic weather repeatedly
    for (int i = 0; i < 5; i++) {
        create_romantic_weather(&todayWeather);
        display_weather(&todayWeather);

        // Pause for dramatic effect
        printf("Let us ponder upon this moment...\n");
        for (int j = 0; j < 3; j++) {
            printf(".");
            fflush(stdout);
            sleep(1);  // Sleep for 1 second
        }
        printf("\n");
    }

    printf("As the night approaches, may the stars twinkle with the memories of this beautiful day.\n");
    printf("Remember, just like the weather, love is unpredictable yet enchanting.\n");

    return 0;
}