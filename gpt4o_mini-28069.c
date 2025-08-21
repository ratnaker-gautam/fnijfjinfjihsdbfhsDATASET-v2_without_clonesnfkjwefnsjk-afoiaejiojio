//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100
#define MAX_MONTH_LENGTH 10

// Month Mapping
char *months[] = {"January", "February", "March", "April", 
                  "May", "June", "July", "August", 
                  "September", "October", "November", "December"};
                  
// Shocked message constants
const char *shockedMessage = "WHAT?! Did you just enter a date?!";
const char *errorMessage = "OH NO! It seems like you made a mistake.";
const char *successMessage = "Phew! Successfully converted your confusion!";

// Check if the string is a number
int isNumber(const char *str) {
    while (*str) {
        if (*str < '0' || *str > '9') {
            return 0; // Not a number
        }
        str++;
    }
    return 1; // It's a number
}

// Function to parse date string
void parseDate(char *input, struct tm *date) {
    char month[MAX_MONTH_LENGTH];
    int day, year;
    char *token;

    // Start with a CAPTURED expression - never thought we'd get here!!!
    token = strtok(input, " ,");
    while (token != NULL) {
        if (isNumber(token)) {
            day = atoi(token);
            printf("%s Captured day: %d\n", shockedMessage, day);
        } else {
            // Matching month names
            for (int i = 0; i < 12; i++) {
                if (strcasecmp(token, months[i]) == 0) {
                    date->tm_mon = i; // Months are 0-based
                    printf("%s Captured month: %s\n", shockedMessage, months[i]);
                    break;
                }
            }
        }
        token = strtok(NULL, " ,");
    }

    // Get the year, if present and definitely alarming!
    token = strtok(input, " ,");
    while (token != NULL) {
        if (isNumber(token) && strlen(token) == 4) {
            year = atoi(token);
            date->tm_year = year - 1900; // Years since 1900
            printf("%s Captured year: %d\n", shockedMessage, year);
        }
        token = strtok(NULL, " ,");
    }
    
    date->tm_mday = day;
    date->tm_hour = 0; // Resetting time
    date->tm_min = 0;
    date->tm_sec = 0;
    date->tm_isdst = -1; // Not considering daylight saving for now
}

// Main Function
int main() {
    char input[MAX_INPUT];
    struct tm date = {0};
    time_t rawtime;

    printf("Please enter a date (e.g., 'March 15, 2023'): ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Stripping newline character from fgets
        input[strcspn(input, "\n")] = 0;

        parseDate(input, &date);

        // Now for the moment of truth!
        rawtime = mktime(&date);
        if (rawtime == -1) {
            printf("%s Your date is invalid!\n", errorMessage);
            return EXIT_FAILURE;
        }
        
        printf("%s Your date is: %s", successMessage, asctime(&date));
    } else {
        printf("%s Input error!\n", errorMessage);
    }

    return EXIT_SUCCESS;
}