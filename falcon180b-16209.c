//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_TEMPERATURES 365

struct day {
    int temperature;
    int precipitation;
};

int main() {
    srand(time(NULL));

    struct day weather[MAX_DAYS];
    int i;

    for (i = 0; i < MAX_DAYS; i++) {
        weather[i].temperature = rand() % 100;
        weather[i].precipitation = rand() % 3;
    }

    printf("Welcome to the weather simulation!\n\n");
    printf("Day 1: Temperature = %d\n", weather[0].temperature);
    printf("Precipitation = %d\n\n", weather[0].precipitation);

    int user_choice;
    while (1) {
        printf("Enter your choice:\n");
        printf("1. View weather for a specific day\n");
        printf("2. View weather for a range of days\n");
        printf("3. Exit\n");
        scanf("%d", &user_choice);

        switch (user_choice) {
            case 1:
                printf("Enter the day number:\n");
                int day_number;
                scanf("%d", &day_number);

                if (day_number < 1 || day_number > MAX_DAYS) {
                    printf("Invalid day number!\n");
                } else {
                    printf("Day %d: Temperature = %d\n", day_number, weather[day_number - 1].temperature);
                    printf("Precipitation = %d\n\n", weather[day_number - 1].precipitation);
                }
                break;

            case 2:
                printf("Enter the start day number:\n");
                int start_day;
                scanf("%d", &start_day);

                printf("Enter the end day number:\n");
                int end_day;
                scanf("%d", &end_day);

                if (start_day < 1 || start_day > MAX_DAYS || end_day < 1 || end_day > MAX_DAYS || start_day > end_day) {
                    printf("Invalid day range!\n");
                } else {
                    printf("Weather for days %d to %d:\n", start_day, end_day);

                    int j;
                    for (j = start_day - 1; j <= end_day - 1; j++) {
                        printf("Day %d: Temperature = %d\n", j + 1, weather[j].temperature);
                        printf("Precipitation = %d\n", weather[j].precipitation);
                    }
                }
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}