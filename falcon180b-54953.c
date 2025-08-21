//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <locale.h>

int main() {
    setlocale(LC_ALL, "en_US.UTF-8");
    int year, month, day;
    char date[50];
    char input[50];
    char *ptr;
    printf("Enter a date in the format 'dd/mm/yyyy': ");
    fgets(input, 50, stdin);
    strcpy(date, input);
    if (strlen(date)!= 10) {
        printf("Invalid date format.\n");
        exit(1);
    }
    if (!isdigit(date[2]) ||!isdigit(date[5]) ||!isdigit(date[8])) {
        printf("Invalid date format.\n");
        exit(1);
    }
    if (date[3]!= '/' || date[6]!= '/') {
        printf("Invalid date format.\n");
        exit(1);
    }
    year = atoi(date);
    if (year < 1000 || year > 9999) {
        printf("Invalid year.\n");
        exit(1);
    }
    month = atoi(date + 3);
    if (month < 1 || month > 12) {
        printf("Invalid month.\n");
        exit(1);
    }
    day = atoi(date + 6);
    if (day < 1 || day > 31) {
        printf("Invalid day.\n");
        exit(1);
    }
    if (month == 2) {
        if (day > 29) {
            printf("Invalid day for February.\n");
            exit(1);
        }
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        if (day > 30) {
            printf("Invalid day for this month.\n");
            exit(1);
        }
    }
    printf("The date is valid.\n");
    return 0;
}