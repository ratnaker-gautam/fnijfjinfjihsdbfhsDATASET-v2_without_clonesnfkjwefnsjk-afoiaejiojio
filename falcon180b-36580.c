//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RAIN_LEVEL 100
#define MIN_RAIN_LEVEL 0
#define MAX_TEMP 50
#define MIN_TEMP -50

int main() {
    srand(time(NULL));
    int rainLevel = rand() % MAX_RAIN_LEVEL;
    int temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    int day = 1;

    printf("Day %d:\n", day);
    printf("Rain level: %d%%\n", rainLevel);
    printf("Temperature: %d degrees Celsius\n", temp);

    while (1) {
        rainLevel += rand() % 10 - 5;
        if (rainLevel < MIN_RAIN_LEVEL) {
            rainLevel = MIN_RAIN_LEVEL;
        } else if (rainLevel > MAX_RAIN_LEVEL) {
            rainLevel = MAX_RAIN_LEVEL;
        }

        temp += rand() % 10 - 5;
        if (temp < MIN_TEMP) {
            temp = MIN_TEMP;
        } else if (temp > MAX_TEMP) {
            temp = MAX_TEMP;
        }

        printf("\nDay %d:\n", day);
        printf("Rain level: %d%%\n", rainLevel);
        printf("Temperature: %d degrees Celsius\n", temp);

        if (rainLevel == MIN_RAIN_LEVEL && temp == MIN_TEMP) {
            printf("The apocalypse has reached its peak. The world is now a barren wasteland.\n");
            break;
        }

        day++;
        if (day % 7 == 0) {
            printf("Week %d has passed.\n", day / 7);
        }
    }

    return 0;
}