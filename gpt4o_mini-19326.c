//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100
#define MAX_MONTH_SIZE 20

const char *months[] = {
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
};

int get_month_number(char *month) {
    for (int i = 0; i < 12; i++) {
        if (strcasecmp(month, months[i]) == 0) {
            return i + 1; // Return month number (1 to 12)
        }
    }
    return -1; // Invalid month
}

void format_date(int day, int month, int year, char *output) {
    sprintf(output, "%04d-%02d-%02d", year, month, day);
}

void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int main() {
    char input[MAX_INPUT_SIZE];
    char output_date[11]; // YYYY-MM-DD format
    int day = 0, month = 0, year = 0;
    
    printf("Natural Language Date Converter\n");
    printf("Enter a date in natural language format (e.g., '3rd January 2023'):\n");
    
    // Get user input
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }

    // Remove new line character from input if it exists
    input[strcspn(input, "\n")] = 0; 

    // Parsing the date
    char *token = strtok(input, " ");
    if (token != NULL) {
        // Expect day
        day = atoi(token);
        token = strtok(NULL, " ");
    }

    if (token != NULL) {
        // Expect month
        month = get_month_number(token);
        token = strtok(NULL, " ");
    }

    if (token != NULL) {
        // Expect year
        year = atoi(token);
    }

    // Validate parsed date
    if (day < 1 || day > 31 || month < 1 || month > 12 || year < 0) {
        fprintf(stderr, "Invalid date entered.\n");
        return 1;
    }

    // Format the validated date
    format_date(day, month, year, output_date);
    
    // Output the result
    printf("Converted date: %s\n", output_date);
    
    return 0;
}