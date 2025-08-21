//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_SIZE 100
#define MAX_DATE_SIZE 30

// Function to convert a date string into a structured date
struct tm convertDate(const char *dateStr) {
    struct tm dateStruct;
    memset(&dateStruct, 0, sizeof(struct tm));
    
    // Split the date string by spaces
    char *token = strtok(dateStr, " ");
    int day, month, year;
    
    // Parse the day
    if (token != NULL) {
        day = atoi(token);
        token = strtok(NULL, " ");
    }
    
    // Parse the month
    if (token != NULL) {
        char *months[] = {"January", "February", "March", "April", "May", "June",
                          "July", "August", "September", "October", "November", "December"};
        
        for (month = 0; month < 12; month++) {
            if (strcmp(token, months[month]) == 0) {
                month++; // month is 0-indexed in struct tm
                break;
            }
        }
        // Only proceed if the month was recognized
        if (month == 12) {
            fprintf(stderr, "Error: Unknown month: %s\n", token);
            exit(1);
        }
        
        token = strtok(NULL, " ");
    }
    
    // Parse the year
    if (token != NULL) {
        year = atoi(token);
    } else {
        fprintf(stderr, "Error: Year is missing.\n");
        exit(1);
    }
    
    // Fill the struct with date values
    dateStruct.tm_mday = day;
    dateStruct.tm_mon = month - 1; // Convert to 0-indexed
    dateStruct.tm_year = year - 1900; // Year since 1900

    return dateStruct;
}

// Function to validate the input date and display it
void displayDate(struct tm date) {
    char formattedDate[MAX_DATE_SIZE];
    strftime(formattedDate, sizeof(formattedDate), "%Y-%m-%d", &date);
    printf("Converted Date: %s\n", formattedDate);
}

// Main function
int main() {
    char inputDate[MAX_INPUT_SIZE];

    printf("Enter a date (e.g., '25 March 2023'): ");
    if (fgets(inputDate, sizeof(inputDate), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Remove the newline character from the input
    inputDate[strcspn(inputDate, "\n")] = '\0';

    // Convert and display the date
    struct tm dateStruct = convertDate(inputDate);
    displayDate(dateStruct);

    return EXIT_SUCCESS;
}