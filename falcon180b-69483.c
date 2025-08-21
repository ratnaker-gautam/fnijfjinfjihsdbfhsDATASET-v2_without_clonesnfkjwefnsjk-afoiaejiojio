//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    
    int temperature;
    int humidity;
    int windSpeed;
    int cloudCover;
    int precipitation;
    int weatherType;
    
    srand(time(NULL));
    
    int weather = rand() % 6;
    
    switch(weather) {
        case 0:
            weatherType = "Sunny";
            break;
        case 1:
            weatherType = "Cloudy";
            cloudCover = rand() % 101;
            printf("Today, the weather is %s with %d%% cloud cover.\n", weatherType, cloudCover);
            break;
        case 2:
            weatherType = "Rainy";
            precipitation = rand() % 101;
            printf("Today, the weather is %s with %d%% chance of precipitation.\n", weatherType, precipitation);
            break;
        case 3:
            weatherType = "Stormy";
            precipitation = rand() % 101;
            printf("Today, the weather is %s with %d%% chance of precipitation.\n", weatherType, precipitation);
            break;
        case 4:
            weatherType = "Snowy";
            precipitation = rand() % 101;
            printf("Today, the weather is %s with %d%% chance of precipitation.\n", weatherType, precipitation);
            break;
        case 5:
            weatherType = "Hazy";
            humidity = rand() % 101;
            printf("Today, the weather is %s with %d%% humidity.\n", weatherType, humidity);
            break;
    }
    
    return 0;
}