//Code Llama-13B DATASET v1.0 Category: Weather simulation ; Style: invasive
/* Weather Simulation Program
 * By: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30
#define HOURS 24
#define MINUTES 60
#define SECONDS 60

typedef struct {
    int temp;
    int humidity;
    int wind_speed;
    int wind_direction;
} weather_data_t;

int main() {
    weather_data_t weather[DAYS][HOURS];
    int day, hour, minute, second;
    int temp_min, temp_max, humidity_min, humidity_max, wind_speed_min, wind_speed_max;

    srand(time(NULL));

    // Initialize weather data
    for (day = 0; day < DAYS; day++) {
        for (hour = 0; hour < HOURS; hour++) {
            weather[day][hour].temp = (rand() % 20) + 10;
            weather[day][hour].humidity = (rand() % 100) + 1;
            weather[day][hour].wind_speed = (rand() % 10) + 1;
            weather[day][hour].wind_direction = (rand() % 360) + 1;
        }
    }

    // Print weather data
    for (day = 0; day < DAYS; day++) {
        printf("Day %d:\n", day + 1);
        for (hour = 0; hour < HOURS; hour++) {
            printf("  Hour %d: %d degC, %d%% humidity, %d m/s wind, %d degrees wind direction\n", hour + 1, weather[day][hour].temp, weather[day][hour].humidity, weather[day][hour].wind_speed, weather[day][hour].wind_direction);
        }
    }

    // Calculate min and max values
    temp_min = temp_max = weather[0][0].temp;
    humidity_min = humidity_max = weather[0][0].humidity;
    wind_speed_min = wind_speed_max = weather[0][0].wind_speed;
    for (day = 0; day < DAYS; day++) {
        for (hour = 0; hour < HOURS; hour++) {
            if (weather[day][hour].temp < temp_min) {
                temp_min = weather[day][hour].temp;
            } else if (weather[day][hour].temp > temp_max) {
                temp_max = weather[day][hour].temp;
            }
            if (weather[day][hour].humidity < humidity_min) {
                humidity_min = weather[day][hour].humidity;
            } else if (weather[day][hour].humidity > humidity_max) {
                humidity_max = weather[day][hour].humidity;
            }
            if (weather[day][hour].wind_speed < wind_speed_min) {
                wind_speed_min = weather[day][hour].wind_speed;
            } else if (weather[day][hour].wind_speed > wind_speed_max) {
                wind_speed_max = weather[day][hour].wind_speed;
            }
        }
    }

    // Print min and max values
    printf("Minimum values:\n");
    printf("  Temperature: %d degC\n", temp_min);
    printf("  Humidity: %d%%\n", humidity_min);
    printf("  Wind speed: %d m/s\n", wind_speed_min);
    printf("Maximum values:\n");
    printf("  Temperature: %d degC\n", temp_max);
    printf("  Humidity: %d%%\n", humidity_max);
    printf("  Wind speed: %d m/s\n", wind_speed_max);

    return 0;
}