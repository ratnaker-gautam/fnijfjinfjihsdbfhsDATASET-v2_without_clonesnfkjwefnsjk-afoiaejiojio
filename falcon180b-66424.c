//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 500

double cloud_coverage(double temperature, double humidity) {
    double coverage = 0.0;

    if (temperature > 25.0 && humidity > 0.7) {
        coverage = 0.8;
    } else if (temperature > 20.0 && humidity > 0.5) {
        coverage = 0.5;
    } else if (temperature > 15.0 && humidity > 0.3) {
        coverage = 0.3;
    } else {
        coverage = 0.0;
    }

    return coverage;
}

double wind_speed(double temperature, double humidity) {
    double speed = 0.0;

    if (temperature > 30.0 && humidity < 0.5) {
        speed = 10.0;
    } else if (temperature > 25.0 && humidity < 0.7) {
        speed = 8.0;
    } else if (temperature > 20.0 && humidity < 0.9) {
        speed = 6.0;
    } else {
        speed = 4.0;
    }

    return speed;
}

double precipitation(double temperature, double humidity) {
    double precip = 0.0;

    if (temperature > 30.0 && humidity > 0.8) {
        precip = 0.2;
    } else if (temperature > 25.0 && humidity > 0.7) {
        precip = 0.1;
    } else {
        precip = 0.0;
    }

    return precip;
}

int main() {
    srand(time(NULL));

    double temperature[N];
    double humidity[N];

    for (int i = 0; i < N; i++) {
        temperature[i] = rand() % 31 + 20.0;
        humidity[i] = rand() % 101 / 100.0;
    }

    for (int i = 0; i < N; i++) {
        printf("Day %d: Temperature = %.2f°C, Humidity = %.2f%%\n", i+1, temperature[i], humidity[i]*100.0);
        printf("Cloud Coverage = %.2f, Wind Speed = %.2f m/s, Precipitation = %.2f mm\n\n", cloud_coverage(temperature[i], humidity[i]), wind_speed(temperature[i], humidity[i]), precipitation(temperature[i], humidity[i]));
    }

    return 0;
}