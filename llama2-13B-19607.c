//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define WEATHER_COLORS \
    "Purple, Blue, Green, Yellow, Red"

// Struct to store weather information
struct weather {
    char type;   // Weather type (e.g. sunny, rainy, etc.)
    int temp;   // Temperature in Celsius
    char desc[20]; // Weather description
};

// Function to generate random weather data
struct weather generate_weather() {
    int i = rand() % WEATHER_TYPES;
    struct weather w;
    w.type = i + 'A'; // Convert index to character
    w.temp = (rand() % 20) - 10; // Temperature between -10 and 10
    sprintf(w.desc, "It's %c outside!", w.type); // Weather description
    return w;
}

// Main function
int main() {
    // Create a weather simulation loop
    for (int i = 0; i < 10; i++) {
        // Generate random weather data
        struct weather w = generate_weather();

        // Print the weather report
        printf("Weather report for %s: %s (%d°C)\n",
               w.desc, w.type, w.temp);

        // Simulate the weather effects
        if (w.type == 'S') { // Sunny
            printf("The sun is shining brightly today! ☀️\n");
        } else if (w.type == 'R') { // Rainy
            printf("It's raining cats and dogs today! 🐾🌧️\n");
        } else if (w.type == 'C') { // Cloudy
            printf("The sky is covered in thick clouds today! 🌫️\n");
        } else if (w.type == 'H') { // Hail
            printf("Hail is falling from the sky! ❄️😱\n");
        } else if (w.type == 'Sn') { // Snowy
            printf("It's snowing heavily today! ❄️🐰\n");
        }
    }
    return 0;
}