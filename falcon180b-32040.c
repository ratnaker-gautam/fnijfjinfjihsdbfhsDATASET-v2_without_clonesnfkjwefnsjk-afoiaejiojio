//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

double love_to_f(double c) {
    return (c * 9.0 / 5.0) + 32.0;
}

int main() {
    int i, j;
    double p;
    char str[100];
    time_t now;
    struct tm *tm;
    double temp;
    double humidity;
    double wind_speed;

    srand(time(0));

    for (i = 0; i < 24; i++) {
        temp = rand() % 30 + 60;
        humidity = rand() % 101;
        wind_speed = rand() % 31 + 1;

        printf("Hour %d: Temperature %.2f°F, Humidity %.2f%%\n", i + 1, temp, humidity);

        if (wind_speed > 0) {
            p = (double) rand() / RAND_MAX;

            if (p < 0.2) {
                strcpy(str, "sunny");
            } else if (p < 0.4) {
                strcpy(str, "cloudy");
            } else if (p < 0.6) {
                strcpy(str, "rainy");
            } else if (p < 0.8) {
                strcpy(str, "stormy");
            } else {
                strcpy(str, "windy");
            }

            printf("Weather: %s\n", str);
        } else {
            printf("Weather: calm\n");
        }

        printf("\n");
    }

    return 0;
}