//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define d 8
#define m 12
#define y 2023

typedef struct d_m_y_s {
    int day;
    int month;
    int year;
    char sign;
} date_s;

date_s convert_date(char *str) {
    date_s date;
    char *token;
    char sign;

    date.year = y;
    date.month = m;
    date.day = d;

    token = strtok(str, "/");
    if (token) {
        date.day = atoi(token);
    }

    token = strtok(NULL, "/");
    if (token) {
        date.month = atoi(token);
    }

    token = strtok(NULL, "/");
    if (token) {
        date.year = atoi(token);
    }

    sign = strchr(str, '+') ? '+' : '-';
    date.sign = sign;

    return date;
}

int main() {
    char str[] = "2/2/2023 +";
    date_s date = convert_date(str);

    printf("Date: %d/%d/%d %c\n", date.day, date.month, date.year, date.sign);

    return 0;
}