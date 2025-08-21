//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DATE_LENGTH 20

struct date {
    int day;
    int month;
    int year;
};

void read_date(char *date_string, struct date *date) {
    char *token = strtok(date_string, "/");
    if (token == NULL) {
        printf("Invalid date format.\n");
        exit(1);
    }
    date->day = atoi(token);
    token = strtok(NULL, "/");
    if (token == NULL) {
        printf("Invalid date format.\n");
        exit(1);
    }
    date->month = atoi(token);
    token = strtok(NULL, "/");
    if (token == NULL) {
        printf("Invalid date format.\n");
        exit(1);
    }
    date->year = atoi(token);
}

void print_date(struct date date) {
    printf("%d/%d/%d\n", date.day, date.month, date.year);
}

int main() {
    char input_date[MAX_DATE_LENGTH];
    struct date date;

    printf("Enter a date in the format dd/mm/yyyy: ");
    fgets(input_date, MAX_DATE_LENGTH, stdin);

    read_date(input_date, &date);

    printf("You entered: ");
    print_date(date);

    return 0;
}