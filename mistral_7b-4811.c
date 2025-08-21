//MISTRAL-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MONTHS "January February March April May June July August September October November December"
#define DELIM "[- /]"

typedef struct Date {
    int day, month, year;
} Date;

Date parseDate(const char* strDate) {
    Date date;
    char monthName[32], *token;
    int day, month, year, i;

    strcpy(monthName, MONTHS);
    date.year = 0;
    date.month = 0;
    date.day = 0;

    token = strtok(strDate, DELIM);
    day = atoi(token);

    token = strtok(NULL, DELIM);

    for (i = 0; i < 12; i++) {
        if (strlen(monthName + i * 3) == strlen(token) && strcmp(monthName + i * 3, token) == 0) {
            date.month = i + 1;
            break;
        }
    }

    if (date.month == 0) {
        printf("Invalid Month: %s\n", token);
        exit(EXIT_FAILURE);
    }

    token = strtok(NULL, DELIM);
    year = atoi(token);

    if (token != NULL) {
        date.year = year;
    } else {
        time_t now = time(NULL);
        struct tm* local = localtime(&now);
        date.year = local->tm_year + 1900;
    }

    return date;
}

void printDate(const Date date) {
    printf("%02d %s %04d\n", date.day, MONTHS[date.month - 1], date.year);
}

int main(int argc, char* argv[]) {
    Date date;

    if (argc != 2) {
        printf("Usage: %s <Date in format DD [MONTH] YYYY>\n", argv[0]);
        return EXIT_FAILURE;
    }

    date = parseDate(argv[1]);
    printDate(date);
    return EXIT_SUCCESS;
}