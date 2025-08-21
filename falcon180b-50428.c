//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STRING_LENGTH 100

// Function to print the current date and time in a natural language format
void print_date_and_time() {
    time_t now;
    struct tm *t;

    time(&now);
    t = localtime(&now);

    printf("Today is %s, ", asctime(t));
    printf("the time is %s.\n", ctime(&now));
}

// Function to convert a date string in YYYY-MM-DD format to a natural language format
void date_to_natural_language(char *date_string) {
    struct tm date_tm;
    strptime(date_string, "%Y-%m-%d", &date_tm);

    printf("The date is %s.\n", asctime(&date_tm));
}

// Function to convert a time string in HH:MM:SS format to a natural language format
void time_to_natural_language(char *time_string) {
    struct tm time_tm;
    strptime(time_string, "%H:%M:%S", &time_tm);

    printf("The time is %s.\n", asctime(&time_tm));
}

int main() {
    char input_string[MAX_STRING_LENGTH];
    char *date_string, *time_string;
    int input_length;

    // Prompt user for input
    printf("Enter a date and/or time in YYYY-MM-DD HH:MM:SS format:\n");
    fgets(input_string, MAX_STRING_LENGTH, stdin);
    input_length = strlen(input_string);

    // Find the date and time in the input string
    date_string = strtok(input_string, " ");
    time_string = strtok(NULL, " ");

    // Convert the date and time to natural language format
    if (date_string!= NULL) {
        date_to_natural_language(date_string);
    }

    if (time_string!= NULL) {
        time_to_natural_language(time_string);
    }

    return 0;
}