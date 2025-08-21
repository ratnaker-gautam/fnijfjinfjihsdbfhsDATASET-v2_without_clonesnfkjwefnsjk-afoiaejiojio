//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 256

// This function converts a date string in "YYYY-MM-DD" format to
// a human-readable string in the format "Month Day, Year".
char* convert_date(const char* date_str) {
    struct tm tm;
    char* result = (char*)malloc(BUFFER_SIZE);
    
    // Initialize the structure to zero
    memset(&tm, 0, sizeof(struct tm));

    // Parse the date string
    if (strptime(date_str, "%Y-%m-%d", &tm) == NULL) {
        free(result);
        return NULL; // Return NULL on parse failure
    }
    
    // Format the final string
    strftime(result, BUFFER_SIZE, "%B %d, %Y", &tm);
    return result;
}

// This function gets user input for a date
void get_user_date(char* buffer) {
    printf("Enter a date in the format YYYY-MM-DD: ");
    fgets(buffer, BUFFER_SIZE, stdin);
    strtok(buffer, "\n"); // Remove newline character
}

// Main function
int main() {
    char date_input[BUFFER_SIZE];
    char* converted_date;

    printf("Welcome to the Creative Date Converter!\n");
    printf("Let's transform your date into a more delightful format.\n\n");

    // Get the user date
    get_user_date(date_input);

    // Convert the date
    converted_date = convert_date(date_input);

    // Check for conversion result
    if (converted_date) {
        printf("The date you entered: %s\n", date_input);
        printf("In a more readable format: %s\n", converted_date);
        free(converted_date); // Free allocated memory
    } else {
        // If conversion fails, display an error
        printf("Oops! It seems there was an issue with your date format.\n");
        printf("Please make sure to use YYYY-MM-DD format.\n");
    }

    printf("\nThank you for using the Creative Date Converter!\n");
    return 0;
}