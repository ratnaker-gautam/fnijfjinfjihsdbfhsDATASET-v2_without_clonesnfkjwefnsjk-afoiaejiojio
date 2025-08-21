//Falcon2-11B DATASET v1.0 Category: Natural Language Date Converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a date
typedef struct {
    int year;
    int month;
    int day;
} Date;

// Function to convert natural language date to Gregorian date
Date convertDate(char* dateString) {
    Date result;
    char* parts[3];
    int i = 0;

    // Split the date string into parts
    parts[i++] = strtok(dateString, "/");
    parts[i++] = strtok(NULL, "/");
    parts[i++] = strtok(NULL, "/");

    // Check if the date is valid
    if (i!= 3 || parts[0] == NULL || parts[1] == NULL || parts[2] == NULL) {
        result.year = -1;
        result.month = -1;
        result.day = -1;
    } else {
        result.year = atoi(parts[0]);
        result.month = atoi(parts[1]);
        result.day = atoi(parts[2]);
    }

    return result;
}

int main() {
    char dateString[100];
    printf("Enter a natural language date (MM/DD/YYYY): ");
    fgets(dateString, sizeof(dateString), stdin);

    // Remove the trailing newline character
    dateString[strcspn(dateString, "\n")] = '\0';

    // Convert the date string to a Gregorian date
    Date gregorianDate = convertDate(dateString);

    // Print the converted date
    printf("Gregorian date: %d/%d/%d\n", gregorianDate.month, gregorianDate.day, gregorianDate.year);

    return 0;
}