//Falcon2-11B DATASET v1.0 Category: Natural Language Date Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Converts a natural language date to a C library date format
// Returns 1 on success, 0 on failure
int naturalToC(char* natural, char* c) {
    // Remove leading and trailing spaces from the input
    natural[strcspn(natural, " ")] = '\0';
    natural[strspn(natural, " ")] = '\0';

    // Check if the date is in the correct format
    if (strlen(natural)!= 10) {
        return 0;
    }

    // Extract the year, month, and day from the input
    int year = atoi(strtok(natural, "-"));
    int month = atoi(strtok(NULL, "-"));
    int day = atoi(strtok(NULL, "-"));

    // Convert the year, month, and day to C library date format
    c[0] = (year + 4800) % 10000; // 100 years = 1 century
    c[1] = (month + 1) % 100; // 100 months = 1 century
    c[2] = day % 100; // 100 days = 1 century
    c[3] = (month / 10) % 10; // 10 months = 1 decade
    c[4] = (day / 10) % 10; // 10 days = 1 decade
    c[5] = (year / 100) % 10; // 100 years = 1 decade
    c[6] = (month / 100) % 10; // 100 months = 1 decade
    c[7] = (day / 100) % 10; // 100 days = 1 decade
    c[8] = (year / 1000) % 10; // 1000 years = 1 millennium
    c[9] = (month / 1000) % 10; // 1000 months = 1 millennium
    c[10] = (day / 1000) % 10; // 1000 days = 1 millennium

    return 1;
}

int main() {
    char natural[11];
    char c[11];

    printf("Enter a natural language date (YYYY-MM-DD): ");
    fgets(natural, sizeof(natural), stdin);

    // Remove the newline character from the input
    natural[strcspn(natural, "\n")] = '\0';

    // Convert the date to C library format
    if (naturalToC(natural, c) == 1) {
        printf("The date in C library format is %s\n", c);
    } else {
        printf("Invalid date format\n");
    }

    return 0;
}