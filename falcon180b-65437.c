//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORD_LENGTH 32

struct date {
    int day;
    int month;
    int year;
};

struct date parse_date(const char* input) {
    struct date result = {0};
    char* endptr = NULL;
    char* token = strtok(input, " ");
    if (token == NULL) {
        printf("Invalid input\n");
        exit(1);
    }
    result.month = atoi(token);
    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Invalid input\n");
        exit(1);
    }
    result.day = atoi(token);
    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Invalid input\n");
        exit(1);
    }
    result.year = atoi(token);
    if (result.month < 1 || result.month > 12 || result.day < 1 || result.day > 31) {
        printf("Invalid date\n");
        exit(1);
    }
    return result;
}

char* format_date(const struct date* date) {
    char* result = malloc(MAX_WORD_LENGTH * sizeof(char));
    strftime(result, MAX_WORD_LENGTH, "%d-%m-%Y", localtime(&date->year));
    return result;
}

int main() {
    char input[MAX_WORD_LENGTH];
    printf("Enter a date in the format DD-MM-YYYY: ");
    fgets(input, MAX_WORD_LENGTH, stdin);
    struct date date = parse_date(input);
    char* formatted_date = format_date(&date);
    printf("Formatted date: %s\n", formatted_date);
    free(formatted_date);
    return 0;
}