//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_DAYS 365
#define N_HOURS 24
#define N_MINUTES 60
#define N_SECONDS 60

double temperature_change(double temperature, double humidity, double wind_speed, int time_of_day) {
    double temp_change = 0.0;

    if (time_of_day == 0) {
        // during the day
        temp_change = temperature * humidity * wind_speed;
    } else {
        // during the night
        temp_change = temperature * humidity * wind_speed * 0.5;
    }

    return temp_change;
}

void weather_simulation(int seed) {
    srand(seed);

    double temperature = 20.0;
    double humidity = 50.0;
    double wind_speed = 5.0;
    int time_of_day = 0;

    for (int i = 0; i < N_DAYS; i++) {
        for (int j = 0; j < N_HOURS; j++) {
            for (int k = 0; k < N_MINUTES; k++) {
                for (int l = 0; l < N_SECONDS; l++) {
                    double temp_change = temperature_change(temperature, humidity, wind_speed, time_of_day);
                    temperature += temp_change;
                }

                if (time_of_day == 0) {
                    // during the day
                    humidity += 5.0;
                    wind_speed += 1.0;
                } else {
                    // during the night
                    humidity -= 5.0;
                    wind_speed -= 1.0;
                }

                time_of_day = (time_of_day + 1) % 2;
            }
        }
    }

    printf("The average temperature after %d days is %.2f degrees Celsius.\n", N_DAYS, temperature);
}

int main() {
    int seed = time(NULL);
    weather_simulation(seed);
    return 0;
}