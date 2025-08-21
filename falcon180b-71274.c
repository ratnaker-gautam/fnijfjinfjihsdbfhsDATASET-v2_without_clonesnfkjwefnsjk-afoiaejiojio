//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_YEAR 365
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60

enum Weather {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
};

struct Day {
    int temperature;
    enum Weather weather;
};

void generate_weather(struct Day* day) {
    int random = rand() % 4;

    switch(random) {
        case 0:
            day->weather = SUNNY;
            day->temperature = rand() % 31 + 20;
            break;
        case 1:
            day->weather = CLOUDY;
            day->temperature = rand() % 21 + 10;
            break;
        case 2:
            day->weather = RAINY;
            day->temperature = rand() % 16 + 5;
            break;
        case 3:
            day->weather = SNOWY;
            day->temperature = rand() % 1 - 5;
            break;
    }
}

void print_day(struct Day day) {
    printf("Today's weather is %s with a temperature of %d degrees.\n",
           day.weather == SUNNY? "sunny" :
           day.weather == CLOUDY? "cloudy" :
           day.weather == RAINY? "rainy" :
           "snowy",
           day.temperature);
}

int main() {
    srand(time(0));

    struct Day current_day;
    generate_weather(&current_day);
    print_day(current_day);

    return 0;
}