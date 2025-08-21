//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    srand(time(NULL)); // seed random number generator with current time

    int num_days = 365; // number of days in a year
    int num_hours = 24; // number of hours in a day
    int num_minutes = 60; // number of minutes in an hour
    int num_seconds = 60; // number of seconds in a minute

    int day, hour, minute, second; // variables to track time

    int temperature = 20; // starting temperature

    FILE *output_file = fopen("weather.txt", "w");

    for (int i = 0; i < num_days; i++) {
        for (int j = 0; j < num_hours; j++) {
            for (int k = 0; k < num_minutes; k++) {
                for (int l = 0; l < num_seconds; l++) {
                    day = i + 1; // calculate day of the year
                    hour = j + 1; // calculate hour of the day
                    minute = k + 1; // calculate minute of the hour
                    second = l + 1; // calculate second of the minute

                    float temperature_change = (rand() % 100) / 100.0; // generate random temperature change

                    temperature += temperature_change; // update temperature

                    if (temperature < -50) { // prevent temperature from going below -50 degrees Celsius
                        temperature = -50;
                    } else if (temperature > 50) { // prevent temperature from going above 50 degrees Celsius
                        temperature = 50;
                    }

                    fprintf(output_file, "%d.%d.%d.%d %.2f\n", day, hour, minute, second, temperature); // write temperature to output file

                    usleep(100000); // pause for 0.1 seconds
                }
            }
        }
    }

    fclose(output_file);

    return 0;
}