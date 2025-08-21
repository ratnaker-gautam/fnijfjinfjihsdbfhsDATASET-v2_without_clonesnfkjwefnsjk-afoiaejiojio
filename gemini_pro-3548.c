//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: relaxed
// Embark on a journey through the annals of time with our whimsical Time Travel Simulator!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Time units for our temporal adventures:
typedef enum {
    YEAR,
    MONTH,
    WEEK,
    DAY,
    HOUR,
    MINUTE,
    SECOND
} TimeUnit;

// Our trusty time machine:
typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} TimeMachine;

// A random time generator for those unexpected temporal leaps:
TimeMachine randomTime() {
    TimeMachine tm;
    tm.year = rand() % 10000;
    tm.month = rand() % 12 + 1;
    tm.day = rand() % 31 + 1;
    tm.hour = rand() % 24;
    tm.minute = rand() % 60;
    tm.second = rand() % 60;
    return tm;
}

// Display the current temporal coordinates:
void displayTime(TimeMachine tm) {
    printf("Current time: %4d-%02d-%02d %02d:%02d:%02d\n", tm.year, tm.month, tm.day, tm.hour, tm.minute, tm.second);
}

// Travel through time!
TimeMachine travelTime(TimeMachine tm, TimeUnit unit, int amount) {
    switch (unit) {
        case YEAR:
            tm.year += amount;
            break;
        case MONTH:
            tm.month += amount;
            if (tm.month > 12) {
                tm.year++;
                tm.month -= 12;
            } else if (tm.month < 1) {
                tm.year--;
                tm.month += 12;
            }
            break;
        case WEEK:
            tm.day += amount * 7;
            break;
        case DAY:
            tm.day += amount;
            break;
        case HOUR:
            tm.hour += amount;
            if (tm.hour > 23) {
                tm.day++;
                tm.hour -= 24;
            } else if (tm.hour < 0) {
                tm.day--;
                tm.hour += 24;
            }
            break;
        case MINUTE:
            tm.minute += amount;
            if (tm.minute > 59) {
                tm.hour++;
                tm.minute -= 60;
            } else if (tm.minute < 0) {
                tm.hour--;
                tm.minute += 60;
            }
            break;
        case SECOND:
            tm.second += amount;
            if (tm.second > 59) {
                tm.minute++;
                tm.second -= 60;
            } else if (tm.second < 0) {
                tm.minute--;
                tm.second += 60;
            }
            break;
    }
    return tm;
}

int main() {
    // Initialize our temporal voyager:
    TimeMachine tm = randomTime();

    // Introduce our time traveler:
    printf("Welcome aboard, intrepid time traveler! Let us explore the tapestry of time!\n\n");

    // Prompt the user for their temporal adventures:
    int choice;
    do {
        printf("1. Display current time\n2. Travel through time\n3. Quit\n\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayTime(tm);
                break;
            case 2:
                // Gather travel details from the user:
                TimeUnit unit;
                int amount;
                printf("Enter time unit (1-7): ");
                scanf("%d", &unit);
                printf("Enter amount to travel: ");
                scanf("%d", &amount);

                // Embark on the temporal journey:
                tm = travelTime(tm, unit, amount);
                displayTime(tm);
                break;
            case 3:
                printf("Farewell, time traveler! May your journeys through the annals of time be ever memorable.\n");
                break;
            default:
                printf("Invalid choice! Please enter a valid option (1-3).\n");
        }
    } while (choice != 3);

    return 0;
}