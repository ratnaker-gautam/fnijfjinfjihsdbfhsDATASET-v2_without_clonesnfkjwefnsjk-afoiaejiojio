//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

void parse_date(char *date_str, int *day, int *month, int *year) {
    char *ptr = strtok(date_str, " /");
    if (ptr == NULL) {
        printf("Invalid date format!\n");
        exit(1);
    }

    *month = atoi(ptr);
    ptr = strtok(NULL, " /");
    if (ptr == NULL) {
        printf("Invalid date format!\n");
        exit(1);
    }

    *day = atoi(ptr);
    ptr = strtok(NULL, " /");
    if (ptr == NULL) {
        printf("Invalid date format!\n");
        exit(1);
    }

    *year = atoi(ptr);
    if (*year < 1000 || *year > 9999) {
        printf("Invalid year!\n");
        exit(1);
    }
}

void convert_date(int day, int month, int year, char *date_str) {
    char *months[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
    sprintf(date_str, "%s %d, %d", months[month - 1], day, year);
}

int main() {
    char input_date[MAX_LEN];
    char output_date[MAX_LEN];

    printf("Enter a date in MM/DD/YYYY format: ");
    fgets(input_date, MAX_LEN, stdin);

    int day, month, year;
    parse_date(input_date, &day, &month, &year);

    convert_date(day, month, year, output_date);

    printf("The date in natural language format is: %s\n", output_date);

    return 0;
}