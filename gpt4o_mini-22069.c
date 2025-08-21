//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// A structure to hold date information
typedef struct {
    int day;
    int month;
    int year;
} Date;

// Function prototypes
void initializeDate(Date *date);
void readInput(char *input, Date *date);
void convertDateToNaturalLanguage(Date date, char *result);
void toProperCase(char *str);

// A function to initialize our date structure
void initializeDate(Date *date) {
    date->day = 0;
    date->month = 0;
    date->year = 0;
}

// A function to read input in the format 'DD/MM/YYYY' and fill the date structure
void readInput(char *input, Date *date) {
    char *token = strtok(input, "/");
    if (token != NULL) {
        date->day = atoi(token);
        token = strtok(NULL, "/");
    }
    if (token != NULL) {
        date->month = atoi(token);
        token = strtok(NULL, "/");
    }
    if (token != NULL) {
        date->year = atoi(token);
    }
}

// This function converts a Date structure into natural language format
void convertDateToNaturalLanguage(Date date, char *result) {
    static const char *months[] = {
        "January", "February", "March", "April",
        "May", "June", "July", "August",
        "September", "October", "November", "December"
    };

    if (date.day == 0 || date.month < 1 || date.month > 12 || date.year < 1) {
        strcpy(result, "Invalid date.");
        return;
    }

    if (date.day == 1) {
        sprintf(result, "the first of %s, %d", months[date.month - 1], date.year);
    } else if (date.day == 21 || date.day == 31) {
        sprintf(result, "the %dst of %s, %d", date.day, months[date.month - 1], date.year);
    } else if (date.day == 2) {
        sprintf(result, "the second of %s, %d", months[date.month - 1], date.year);
    } else if (date.day == 22) {
        sprintf(result, "the %dnd of %s, %d", date.day, months[date.month - 1], date.year);
    } else if (date.day == 3) {
        sprintf(result, "the third of %s, %d", months[date.month - 1], date.year);
    } else if (date.day >= 4 && date.day <= 20) {
        sprintf(result, "the %dth of %s, %d", date.day, months[date.month - 1], date.year);
    } else if (date.day >= 24 && date.day <= 30) {
        sprintf(result, "the %dth of %s, %d", date.day, months[date.month - 1], date.year);
    }
}

// Function to convert the date input to proper casing
void toProperCase(char *str) {
    int capitalizeNext = 1;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ') {
            capitalizeNext = 1;
        } else if (capitalizeNext) {
            str[i] = toupper(str[i]);
            capitalizeNext = 0;
        } else {
            str[i] = tolower(str[i]);
        }
    }
}

int main() {
    char input[11]; // To hold input date in 'DD/MM/YYYY' format
    Date date;
    char result[100];

    initializeDate(&date);

    printf("Enter a date (format: DD/MM/YYYY): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline from input

    readInput(input, &date);
    convertDateToNaturalLanguage(date, result);
    toProperCase(result);

    printf("Natural Language Date: %s\n", result);
    return 0;
}