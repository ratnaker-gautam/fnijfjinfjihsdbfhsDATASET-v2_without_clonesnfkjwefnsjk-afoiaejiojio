//Falcon-180B DATASET v1.0 Category: Educational ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max (inclusive)
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random string of length n
char* rand_str(int n) {
    char* str = (char*) malloc((n + 1) * sizeof(char));
    for (int i = 0; i < n; i++) {
        str[i] = rand() % 26 + 'a';
    }
    str[n] = '\0';
    return str;
}

// Function to generate a random date between start and end (inclusive)
struct tm rand_date(struct tm start, struct tm end) {
    struct tm result;
    result.tm_sec = rand() % 60;
    result.tm_min = rand() % 60;
    result.tm_hour = rand() % 24;
    result.tm_mday = rand_num(start.tm_mday, end.tm_mday);
    result.tm_mon = rand_num(start.tm_mon, end.tm_mon);
    result.tm_year = rand_num(start.tm_year, end.tm_year);
    result.tm_isdst = -1;
    return result;
}

// Function to print a random date in the format "YYYY-MM-DD HH:MM:SS"
void print_date(struct tm date) {
    printf("%04d-%02d-%02d %02d:%02d:%02d\n",
           date.tm_year + 1900, date.tm_mon + 1, date.tm_mday,
           date.tm_hour, date.tm_min, date.tm_sec);
}

int main() {
    srand(time(NULL));

    // Example usage
    struct tm start_date = {0};
    start_date.tm_year = 2021 - 10;
    start_date.tm_mon = 0;
    start_date.tm_mday = 1;

    struct tm end_date = {0};
    end_date.tm_year = 2021;
    end_date.tm_mon = 11;
    end_date.tm_mday = 31;

    for (int i = 0; i < 10; i++) {
        struct tm date = rand_date(start_date, end_date);
        printf("Random date %d: ", i + 1);
        print_date(date);
    }

    return 0;
}