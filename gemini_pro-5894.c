//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ROWS 100
#define MAX_COLS 100

// Global variables
double temperature[MAX_ROWS][MAX_COLS];
double humidity[MAX_ROWS][MAX_COLS];
double wind_speed[MAX_ROWS][MAX_COLS];
double wind_direction[MAX_ROWS][MAX_COLS];
double precipitation[MAX_ROWS][MAX_COLS];

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Set initial weather conditions
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            temperature[i][j] = 20.0 + (rand() % 10) / 10.0;
            humidity[i][j] = 50.0 + (rand() % 10) / 10.0;
            wind_speed[i][j] = 5.0 + (rand() % 10) / 10.0;
            wind_direction[i][j] = rand() % 360;
            precipitation[i][j] = 0.0;
        }
    }

    // Simulate weather for 100 time steps
    for (int t = 0; t < 100; t++) {
        // Update temperature
        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                // Calculate temperature change due to wind
                double wind_chill = 13.12 + 0.6215 * temperature[i][j] - 11.37 * pow(wind_speed[i][j], 0.16) + 0.3965 * temperature[i][j] * pow(wind_speed[i][j], 0.16);
                temperature[i][j] = temperature[i][j] - wind_chill * 0.1;

                // Calculate temperature change due to radiation
                double radiation_cooling = 0.01 * (temperature[i][j] - 10.0);
                temperature[i][j] = temperature[i][j] - radiation_cooling;

                // Calculate temperature change due to convection
                double convection_heating = 0.02 * (temperature[i][j] - 20.0);
                temperature[i][j] = temperature[i][j] + convection_heating;
            }
        }

        // Update humidity
        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                // Calculate humidity change due to evaporation
                double evaporation = 0.01 * (humidity[i][j] - 50.0);
                humidity[i][j] = humidity[i][j] - evaporation;

                // Calculate humidity change due to condensation
                double condensation = 0.02 * (humidity[i][j] - 80.0);
                humidity[i][j] = humidity[i][j] + condensation;
            }
        }

        // Update wind speed
        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                // Calculate wind speed change due to friction
                double friction = 0.01 * wind_speed[i][j];
                wind_speed[i][j] = wind_speed[i][j] - friction;

                // Calculate wind speed change due to pressure gradient
                double pressure_gradient = 0.02 * (temperature[i][j] - temperature[i + 1][j]);
                wind_speed[i][j] = wind_speed[i][j] + pressure_gradient;
            }
        }

        // Update wind direction
        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                // Calculate wind direction change due to Coriolis effect
                double coriolis = 0.01 * wind_speed[i][j] * sin(wind_direction[i][j] * M_PI / 180.0);
                wind_direction[i][j] = wind_direction[i][j] + coriolis;
            }
        }

        // Calculate precipitation
        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                precipitation[i][j] = 0.01 * humidity[i][j];
            }
        }
    }

    // Print weather conditions
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("Temperature: %.1f, Humidity: %.1f, Wind speed: %.1f, Wind direction: %.0f, Precipitation: %.1f\n", temperature[i][j], humidity[i][j], wind_speed[i][j], wind_direction[i][j], precipitation[i][j]);
        }
    }

    return 0;
}