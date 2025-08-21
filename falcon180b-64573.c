//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_DATE_LENGTH 20

struct tm get_date(char *date_string) {
    struct tm result = {0};
    char *token;
    int year, month, day;

    token = strtok(date_string, " ");
    if (token == NULL) {
        printf("Error: Invalid date format.\n");
        exit(1);
    }
    year = atoi(token);

    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Error: Invalid date format.\n");
        exit(1);
    }
    month = atoi(token);

    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Error: Invalid date format.\n");
        exit(1);
    }
    day = atoi(token);

    result.tm_year = year - 1900;
    result.tm_mon = month - 1;
    result.tm_mday = day;

    return result;
}

char *format_date(struct tm date) {
    char result[MAX_DATE_LENGTH];
    strftime(result, MAX_DATE_LENGTH, "%d %B %Y", &date);
    return strdup(result);
}

int main() {
    char input_date[MAX_DATE_LENGTH];
    struct tm date;
    char *formatted_date;

    printf("Enter a date in the format dd/mm/yyyy: ");
    fgets(input_date, MAX_DATE_LENGTH, stdin);

    date = get_date(input_date);
    formatted_date = format_date(date);

    printf("The formatted date is: %s\n", formatted_date);

    free(formatted_date);
    return 0;
}