//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_YEAR 9999
#define MIN_YEAR 1900

struct Date {
    int day;
    int month;
    int year;
};

int isLeapYear(int year) {
    if (year % 4 == 0 && year % 100!= 0) {
        return 1;
    } else if (year % 400 == 0) {
        return 1;
    }
    return 0;
}

void printDate(struct Date date) {
    printf("%d-%02d-%02d\n", date.year, date.month, date.day);
}

int main() {
    srand(time(NULL));
    int targetYear = rand() % (MAX_YEAR - MIN_YEAR + 1) + MIN_YEAR;
    int currentYear = MIN_YEAR;
    struct Date currentDate, targetDate;

    printf("Welcome to the Cyberpunk Time Travel Simulator!\n");
    printf("You are about to embark on a journey through time.\n");
    printf("Your destination: %d\n", targetYear);

    while (currentYear!= targetYear) {
        currentDate.day = rand() % 30 + 1;
        currentDate.month = rand() % 12 + 1;
        currentDate.year = currentYear;

        printDate(currentDate);
        printf("You are currently in the year %d.\n", currentYear);

        if (currentYear < targetYear) {
            currentYear++;
        } else {
            currentYear--;
        }

        if (isLeapYear(currentDate.year)) {
            printf("This year is a leap year!\n");
        } else {
            printf("This year is not a leap year.\n");
        }

        printf("\n");
    }

    targetDate.day = rand() % 30 + 1;
    targetDate.month = rand() % 12 + 1;
    targetDate.year = targetYear;

    printDate(targetDate);
    printf("You have arrived in the year %d.\n", targetYear);

    return 0;
}