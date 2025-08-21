//MISTRAL-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MONTH_NAMES_LENGTH 32
#define MONTHS_NUM 12

typedef struct {
    int day;
    int month;
    int year;
} Date;

char* monthNames[MONTHS_NUM][MAX_MONTH_NAMES_LENGTH] = {
    {"January", "01"},
    {"February", "02"},
    {"March", "03"},
    {"April", "04"},
    {"May", "05"},
    {"June", "06"},
    {"July", "07"},
    {"August", "08"},
    {"September", "09"},
    {"October", "10"},
    {"November", "11"},
    {"December", "12"}
};

void parseDate(const char* dateString, Date* date) {
    int day, month, year, index;
    char monthName[MAX_MONTH_NAMES_LENGTH];

    sscanf(dateString, "%d %s %d", &day, monthName, &year);

    for (index = 0; index < MONTHS_NUM; index++) {
        if (strcmp(monthName, monthNames[index][0]) == 0) {
            month = index + 1;
            break;
        }
    }

    date->day = day;
    date->month = month;
    date->year = year;
}

void printDate(const Date* date) {
    printf("%d-%02d-%02d", date->year, date->month, date->day);
}

int main() {
    int i;
    char input[100];
    Date date;

    for (i = 0; i < 10; i++) {
        printf("Enter a date (dd MMM yyyy): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        parseDate(input, &date);
        printDate(&date);
        printf("\n");
    }

    return 0;
}