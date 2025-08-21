//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAY_LENGTH 86400  // number of seconds in a day
#define MIN_TEMP 0      // minimum temperature (in Celsius)
#define MAX_TEMP 30     // maximum temperature (in Celsius)
#define AVG_PRECIP 50   // average precipitation (in millimeters)

// function to generate random temperature values
int random_temperature(void) {
    return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// function to generate random precipitation values
int random_precipitation(void) {
    return (rand() % (AVG_PRECIP + 1)) + 1;  // AVG_PRECIP + 1 to ensure non-zero precipitation
}

// function to generate weather data for a given location over a 24-hour period
void generate_weather(int hour) {
    int temp, prec;

    // temperature
    temp = random_temperature();
    if (hour < 12) {
        temp += 2;  // temperature increases by 2 degrees Celsius after noon
    }

    // precipitation
    prec = random_precipitation();

    // print weather data for the current hour
    printf("%02d:%.2f°C,%.2f mm of precipitation\n", hour, temp, prec);

    // increment hour and repeat for the next hour
    hour++;
    if (hour > 24) {
        hour = 0;  // repeat the cycle
    }
}

int main() {
    srand(time(NULL));  // seed the random number generator

    // print a heading
    printf("Weather for a given location over a 24-hour period\n");

    // loop over the 24 hours of the day
    for (int hour = 0; hour < 24; hour++) {
        generate_weather(hour);
    }

    return 0;
}