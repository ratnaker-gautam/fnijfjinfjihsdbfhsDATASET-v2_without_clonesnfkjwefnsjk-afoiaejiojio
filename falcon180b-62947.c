//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int i, j, k;
    int temp;
    int humidity;
    int wind_speed;
    int wind_direction;
    int clouds;
    int precipitation;
    int visibility;
    int pressure;
    int uv_index;
    int ozone;
    int air_quality;

    srand(time(NULL));

    for(i = 0; i < 24; i++)
    {
        temp = rand() % 100 + 1;
        humidity = rand() % 101;
        wind_speed = rand() % 101;
        wind_direction = rand() % 361;
        clouds = rand() % 101;
        precipitation = rand() % 101;
        visibility = rand() % 101;
        pressure = rand() % 101;
        uv_index = rand() % 101;
        ozone = rand() % 101;
        air_quality = rand() % 101;

        printf("Hour %d:\n", i+1);
        printf("Temperature: %d degrees\n", temp);
        printf("Humidity: %d%%\n", humidity);
        printf("Wind Speed: %d km/h\n", wind_speed);
        printf("Wind Direction: %d degrees\n", wind_direction);
        printf("Cloud Cover: %d%%\n", clouds);
        printf("Precipitation Chance: %d%%\n", precipitation);
        printf("Visibility: %d meters\n", visibility);
        printf("Air Pressure: %d hPa\n", pressure);
        printf("UV Index: %d\n", uv_index);
        printf("Ozone Level: %d\n", ozone);
        printf("Air Quality: %d\n", air_quality);
        printf("\n");
    }

    return 0;
}