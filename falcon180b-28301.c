//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_HOURS 24
#define MAX_MINUTES 60
#define MAX_SECONDS 60

typedef struct {
    int day;
    int hour;
    int minute;
    int second;
} Time;

void print_time(Time t) {
    printf("%d:%d:%d:%d\n", t.day, t.hour, t.minute, t.second);
}

int main() {
    srand(time(NULL));

    int days = rand() % MAX_DAYS + 1;
    int hours = rand() % MAX_HOURS + 1;
    int minutes = rand() % MAX_MINUTES + 1;
    int seconds = rand() % MAX_SECONDS + 1;

    Time start_time = {days, hours, minutes, seconds};

    printf("Weather simulation starting at ");
    print_time(start_time);

    int temp = rand() % 21 + 20;
    printf("Current temperature: %d degrees Celsius\n", temp);

    for (int i = 0; i < days; i++) {
        for (int j = 0; j < hours; j++) {
            for (int k = 0; k < minutes; k++) {
                for (int l = 0; l < seconds; l++) {
                    temp += rand() % 5 - 2;
                    if (temp < 0) {
                        temp = 0;
                    } else if (temp > 40) {
                        temp = 40;
                    }
                    printf("Current temperature: %d degrees Celsius\n", temp);
                }
            }
        }
    }

    return 0;
}