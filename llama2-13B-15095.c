//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DAY_LENGHT 86400  // 24 hours in seconds
#define WEATHER_TYPES 5  // number of weather conditions
#define MAX_WEATHER_STRLEN 50  // maximum length of weather string

typedef struct weather {
    char name[50];  // weather condition name (e.g. "sunny", "rainy", etc.)
    float temp;     // current temperature (in Celsius)
    float humidity;  // current humidity (as a percentage)
} weather_t;

weather_t weather[5];  // array of weather conditions

void init_weather(void);  // initialize weather conditions
void update_weather(void);  // update weather conditions based on time of day
void print_weather(void);  // print current weather conditions

int main(void) {
    init_weather();

    for (int i = 0; i < 10; i++) {
        update_weather();
        print_weather();
        sleep(1);  // simulate 1 second passing
    }

    return 0;
}

void init_weather(void) {
    int i;

    for (i = 0; i < 5; i++) {
        weather[i].name[0] = 'S';  // initialize all weather conditions to "sunny"
        weather[i].temp = 20 + (i * 5);  // initialize temperatures to a range of 20-35
        weather[i].humidity = 60 + (i * 10);  // initialize humidities to a range of 60-80
    }
}

void update_weather(void) {
    int i;

    for (i = 0; i < 5; i++) {
        weather[i].name[0] = 'S' + (i % 2);  // update weather conditions based on time of day
        weather[i].temp += (i * 2) % 10 - 5;  // update temperatures based on time of day
        weather[i].humidity += (i * 2) % 10 - 5;  // update humidities based on time of day
    }
}

void print_weather(void) {
    int i;

    for (i = 0; i < 5; i++) {
        printf("%d: %s, %3.1f°C, %3.1f%%\n", i, weather[i].name, weather[i].temp, weather[i].humidity);
    }
}