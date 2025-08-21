//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <locale.h>

#define MAX_DATE_LENGTH 100
#define MONTH_NAMES_LENGTH 12

enum {
    JANUARY = 0,
    FEBRUARY,
    MARCH,
    APRIL,
    MAY,
    JUNE,
    JULY,
    AUGUST,
    SEPTEMBER,
    OCTOBER,
    NOVEMBER,
    DECEMBER
};

struct tm parse_date(const char* date_str) {
    struct tm result = {0};
    strptime(date_str, "%d %b %Y", &result);
    return result;
}

void print_date(const struct tm* date) {
    char buffer[MAX_DATE_LENGTH];
    strftime(buffer, MAX_DATE_LENGTH, "%A, %d %B %Y", date);
    printf("%s\n", buffer);
}

int main() {
    setlocale(LC_TIME, "");
    char input_date[MAX_DATE_LENGTH];

    printf("Enter a date in the format 'dd mmm yyyy': ");
    fgets(input_date, MAX_DATE_LENGTH, stdin);
    input_date[strcspn(input_date, "\n")] = '\0';

    struct tm date = parse_date(input_date);
    if (date.tm_year < 100) {
        date.tm_year += 1900;
    }

    print_date(&date);

    return 0;
}