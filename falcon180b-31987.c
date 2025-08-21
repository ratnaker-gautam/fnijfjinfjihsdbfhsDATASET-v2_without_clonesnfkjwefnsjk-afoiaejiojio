//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Function to check if a string is a valid date
int is_valid_date(const char* str) {
    struct tm date;
    strptime(str, "%Y-%m-%d", &date);
    return!mktime(&date);
}

int main() {
    char input[100];
    char* token;
    int year, month, day;

    // Prompt user for a date in MM/DD/YYYY format
    printf("Enter a date in MM/DD/YYYY format: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Tokenize input string
    token = strtok(input, "/");
    if (token == NULL) {
        printf("Invalid date format.\n");
        return 1;
    }
    month = atoi(token);
    token = strtok(NULL, "/");
    if (token == NULL) {
        printf("Invalid date format.\n");
        return 1;
    }
    day = atoi(token);
    token = strtok(NULL, "/");
    if (token == NULL) {
        printf("Invalid date format.\n");
        return 1;
    }
    year = atoi(token);

    // Check if date is valid
    if (!is_valid_date(input)) {
        printf("Invalid date.\n");
        return 1;
    }

    // Convert date to natural language format
    char* month_str;
    switch (month) {
        case 1:
            month_str = "January";
            break;
        case 2:
            month_str = "February";
            break;
        case 3:
            month_str = "March";
            break;
        case 4:
            month_str = "April";
            break;
        case 5:
            month_str = "May";
            break;
        case 6:
            month_str = "June";
            break;
        case 7:
            month_str = "July";
            break;
        case 8:
            month_str = "August";
            break;
        case 9:
            month_str = "September";
            break;
        case 10:
            month_str = "October";
            break;
        case 11:
            month_str = "November";
            break;
        case 12:
            month_str = "December";
            break;
        default:
            printf("Invalid month.\n");
            return 1;
    }
    printf("The date is %s %d, %d.\n", month_str, day, year);

    return 0;
}