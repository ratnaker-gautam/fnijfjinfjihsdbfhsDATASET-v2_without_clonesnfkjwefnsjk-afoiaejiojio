//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int is_valid_date(char* str, int* day, int* month, int* year);

int main() {
    char input[MAX_LENGTH];
    int day, month, year;

    printf("Enter a date in the format 'dd/mm/yyyy': ");
    fgets(input, MAX_LENGTH, stdin);

    if (is_valid_date(input, &day, &month, &year)) {
        printf("The date is valid.\n");
    } else {
        printf("The date is not valid.\n");
    }

    return 0;
}

int is_valid_date(char* str, int* day, int* month, int* year) {
    int len = strlen(str);
    int i, j;
    char* token;

    if (len!= 10 || str[2]!= '/' || str[5]!= '/') {
        return 0;
    }

    token = strtok(str, "/");
    if (token == NULL) {
        return 0;
    }

    *day = atoi(token);
    if (*day < 1 || *day > 31) {
        return 0;
    }

    token = strtok(NULL, "/");
    if (token == NULL) {
        return 0;
    }

    *month = atoi(token);
    if (*month < 1 || *month > 12) {
        return 0;
    }

    token = strtok(NULL, "/");
    if (token == NULL) {
        return 0;
    }

    *year = atoi(token);
    if (*year < 1000 || *year > 9999) {
        return 0;
    }

    return 1;
}