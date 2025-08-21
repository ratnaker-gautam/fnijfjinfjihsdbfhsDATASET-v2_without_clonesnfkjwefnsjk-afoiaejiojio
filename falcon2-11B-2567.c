//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to simulate weather forecast
void forecast() {
    int day_of_week;

    printf("\n");

    printf("=========================================\n");
    printf("| Weather Forecast |               |    |\n");
    printf("=========================================\n");
    printf("|                 |               |    |\n");
    printf("|                 |               |    |\n");
    printf("|                 |               |    |\n");
    printf("=========================================\n");

    for (day_of_week = 0; day_of_week < 7; day_of_week++) {
        switch (day_of_week) {
            case 0:
                printf("Monday: Rainy\n");
                break;
            case 1:
                printf("Tuesday: Sunny\n");
                break;
            case 2:
                printf("Wednesday: Cloudy\n");
                break;
            case 3:
                printf("Thursday: Rainy\n");
                break;
            case 4:
                printf("Friday: Sunny\n");
                break;
            case 5:
                printf("Saturday: Cloudy\n");
                break;
            case 6:
                printf("Sunday: Rainy\n");
                break;
            default:
                printf("Invalid day\n");
                break;
        }
    }
}

int main() {
    forecast();

    return 0;
}