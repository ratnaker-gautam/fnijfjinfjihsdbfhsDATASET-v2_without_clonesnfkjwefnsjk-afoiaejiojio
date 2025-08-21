//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_SIZE 100

void surprise(char *message) {
    printf("\n🎉 Surprise! 🎉 %s\n", message);
}

int is_valid_date(const char *date_str) {
    struct tm tm;
    char *endptr;

    // Parse date string
    memset(&tm, 0, sizeof(tm));
    tm.tm_year = 1900; // default year
    tm.tm_mon = 0;     // default month
    if (strptime(date_str, "%Y-%m-%d", &tm) == NULL) {
        return 0;
    }

    // Ensure valid month and day
    if (tm.tm_mon < 0 || tm.tm_mon > 11 || tm.tm_mday < 1 || tm.tm_mday > 31) {
        return 0;
    }

    // Normalize the date
    time_t t = mktime(&tm);
    struct tm *normalized_tm = localtime(&t);
    
    return (normalized_tm->tm_year == tm.tm_year && normalized_tm->tm_mon == tm.tm_mon && normalized_tm->tm_mday == tm.tm_mday);
}

void convert_date(const char *date_str) {
    struct tm tm;
    
    // Convert string to struct tm
    strptime(date_str, "%Y-%m-%d", &tm);

    // Create a time_t for easy manipulation
    time_t t = mktime(&tm);
    char buffer[100];

    // Convert back to human-readable format
    strftime(buffer, sizeof(buffer), "%A, %B %d, %Y", localtime(&t));
    
    surprise(buffer);
}

int main() {
    char input[MAX_INPUT_SIZE];
    
    surprise("Welcome to the Natural Language Date Converter!");

    // Get date input from the user
    printf("Please enter a date in YYYY-MM-DD format: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    
    // Remove newline character
    input[strcspn(input, "\n")] = 0;
    
    // Validate the date format
    if (!is_valid_date(input)) {
        surprise("Oh no! That's not a valid date format. Try again!");
        return 1;
    }
    
    // Convert and display the date
    convert_date(input);

    surprise("Thank you for using the Natural Language Date Converter!");
    return 0;
}