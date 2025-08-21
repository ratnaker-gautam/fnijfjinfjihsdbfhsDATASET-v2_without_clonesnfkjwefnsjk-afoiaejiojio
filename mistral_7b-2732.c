//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WEATHERS 5

typedef struct {
    char description[20];
    float temperature;
    int humidity;
} Weather;

void generate_romantic_weather(Weather* weather) {
    int index = rand() % MAX_WEATHERS;

    switch(index) {
        case 0:
            strcpy(weather->description, "A gentle breeze carries the scent of roses through the air, as the sun sets and paints the sky with hues of pink and orange.");
            weather->temperature = 20.5;
            weather->humidity = 60;
            break;
        case 1:
            strcpy(weather->description, "The rain falls softly upon your face, each droplet a gentle caress, as the thunder rumbles in the distance, a symphony of passion and longing.");
            weather->temperature = 15.3;
            weather->humidity = 85;
            break;
        case 2:
            strcpy(weather->description, "The stars twinkle above, casting their soft light upon the earth below, as a cool breeze carries the scent of pine and woodsmoke through the air, a reminder of the warmth and comfort of home and hearth.");
            weather->temperature = 10.2;
            weather->humidity = 45;
            break;
        case 3:
            strcpy(weather->description, "The sun beats down upon your face, a fierce and passionate lover, as the waves crash against the shore, a symphony of love and desire, and the sand between your toes, a reminder of the earth's enduring beauty and strength.");
            weather->temperature = 25.6;
            weather->humidity = 35;
            break;
        case 4:
            strcpy(weather->description, "The snow falls gently upon the earth, a soft and tender lover, as the world is wrapped in a blanket of white, a reminder of the beauty and purity of love and the world around us.");
            weather->temperature = 5.0;
            weather->humidity = 70;
            break;
    }
}

int main() {
    Weather current_weather;
    srand(time(NULL));

    while(1) {
        generate_romantic_weather(&current_weather);
        printf("\n%s\n", current_weather.description);
        printf("Temperature: %.1f degrees Celsius\n", current_weather.temperature);
        printf("Humidity: %d%%\n", current_weather.humidity);
        printf("\nPress any key to generate a new weather report...\n");
        getchar();
    }

    return 0;
}