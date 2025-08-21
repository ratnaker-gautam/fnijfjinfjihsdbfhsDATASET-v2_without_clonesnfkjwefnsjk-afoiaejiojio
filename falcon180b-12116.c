//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TIME_TRAVEL_SPEED 1000 // milliseconds

struct timeval current_time;
struct timeval target_time;

void set_target_time(int year, int month, int day, int hour, int min, int sec) {
    struct tm tm;
    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;
    tm.tm_hour = hour;
    tm.tm_min = min;
    tm.tm_sec = sec;

    target_time.tv_sec = mktime(&tm);
    target_time.tv_usec = 0;
}

int main() {
    printf("Welcome to the Time Travel Simulator!\n");

    gettimeofday(&current_time, NULL);
    printf("Current time: %s", ctime(&current_time.tv_sec));

    int year, month, day, hour, min, sec;
    printf("Enter target date and time (YYYY-MM-DD HH:MM:SS): ");
    scanf("%d-%d-%d %d:%d:%d", &year, &month, &day, &hour, &min, &sec);

    set_target_time(year, month, day, hour, min, sec);

    while (1) {
        gettimeofday(&current_time, NULL);
        printf("Current time: %s", ctime(&current_time.tv_sec));

        if (current_time.tv_sec == target_time.tv_sec && current_time.tv_usec == target_time.tv_usec) {
            printf("\nTime travel successful! You have arrived at your destination.\n");
            break;
        } else if (current_time.tv_sec > target_time.tv_sec ||
                   (current_time.tv_sec == target_time.tv_sec && current_time.tv_usec > target_time.tv_usec)) {
            printf("\nTime travel failed. You have overshot your target time.\n");
            break;
        }

        usleep(TIME_TRAVEL_SPEED);
    }

    return 0;
}