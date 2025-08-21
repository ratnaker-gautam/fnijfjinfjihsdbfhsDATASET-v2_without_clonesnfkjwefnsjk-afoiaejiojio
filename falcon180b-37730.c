//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <locale.h>

#define MAX_LENGTH 100

// Function to check if a string is a valid date
int is_valid_date(char* str) {
    struct tm tm;
    strptime(str, "%d-%m-%Y", &tm);
    return tm.tm_year >= 1000 && tm.tm_year <= 9999;
}

// Function to convert a date string to a struct tm
void string_to_tm(char* str, struct tm* tm) {
    strptime(str, "%d-%m-%Y", tm);
}

// Function to convert a struct tm to a date string
void tm_to_string(struct tm* tm, char* str) {
    strftime(str, MAX_LENGTH, "%d-%m-%Y", tm);
}

// Function to get the current date
void get_current_date(struct tm* tm) {
    time_t now = time(NULL);
    localtime_r(&now, tm);
}

int main() {
    setlocale(LC_ALL, "");
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    struct tm tm;

    // Get user input
    printf("Enter a date in DD-MM-YYYY format: ");
    fgets(input, MAX_LENGTH, stdin);

    // Convert input string to struct tm
    string_to_tm(input, &tm);

    // Check if input string is a valid date
    if (!is_valid_date(input)) {
        printf("Invalid date\n");
        return 1;
    }

    // Get the current date
    get_current_date(&tm);

    // Convert current date to string
    tm_to_string(&tm, output);

    // Print the result
    printf("Today's date is: %s\n", output);

    return 0;
}