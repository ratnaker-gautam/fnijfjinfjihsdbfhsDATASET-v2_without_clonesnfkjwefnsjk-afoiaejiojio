//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LEN 256

// Function prototypes
void parseDate(const char *input, int *year, int *month, int *day);
int isNumeric(const char *str);
void extractNumber(const char **inputPtr, int *number);
void extractMonth(const char **inputPtr, int *month);
void getCurrentDate(int *year, int *month, int *day);
void printDate(int year, int month, int day);

// Main function
int main() {
    char input[MAX_INPUT_LEN];
    int year = 0, month = 0, day = 0;

    printf("Enter a date (e.g., 'tomorrow', 'March 5th', 'next Friday', 'December 25, 2022'): ");
    fgets(input, MAX_INPUT_LEN, stdin);
    input[strcspn(input, "\n")] = 0; // Remove new line character from input

    parseDate(input, &year, &month, &day);
    
    if (year != 0 && month != 0 && day != 0) {
        printDate(year, month, day);
    } else {
        printf("Could not parse the date from the input.\n");
    }

    return 0;
}

// Recursive function to parse the input date
void parseDate(const char *input, int *year, int *month, int *day) {
    const char *ptr = input;
    char nextInput[MAX_INPUT_LEN];

    // Handling for "tomorrow" or "today"
    if (strcmp(ptr, "today") == 0) {
        getCurrentDate(year, month, day);
        return;
    } else if (strcmp(ptr, "tomorrow") == 0) {
        getCurrentDate(year, month, day);
        (*day)++; // Move to next day
        return;
    } else if (strncmp(ptr, "next ", 5) == 0) {
        ptr += 5; // Skip "next "
        extractMonth(&ptr, month);
        getCurrentDate(year, month, day);
        (*day)++; // Move to next week
        return;
    } else if (strncmp(ptr, "last ", 5) == 0) {
        ptr += 5; // Skip "last "
        extractMonth(&ptr, month);
        getCurrentDate(year, month, day);
        (*day)--; // Move to last week
        return;
    }

    // Extract a month followed by a number
    extractMonth(&ptr, month);
    extractNumber(&ptr, day);

    // Optional year extraction
    if (isNumeric(ptr)) {
        *year = atoi(ptr);
    }
}

// Function to extract a number from the string
void extractNumber(const char **inputPtr, int *number) {
    char numberStr[4];
    int i = 0;
    
    while (**inputPtr && isdigit(**inputPtr) && i < 3) {
        numberStr[i++] = **inputPtr;
        (*inputPtr)++;
    }
    numberStr[i] = '\0';

    if (i > 0) {
        *number = atoi(numberStr);
    }
}

// Function to extract a month from the string
void extractMonth(const char **inputPtr, int *month) {
    if (strncmp(*inputPtr, "January", 7) == 0) {
        *month = 1; *inputPtr += 7;
    } else if (strncmp(*inputPtr, "February", 8) == 0) {
        *month = 2; *inputPtr += 8;
    } else if (strncmp(*inputPtr, "March", 5) == 0) {
        *month = 3; *inputPtr += 5;
    } else if (strncmp(*inputPtr, "April", 5) == 0) {
        *month = 4; *inputPtr += 5;
    } else if (strncmp(*inputPtr, "May", 3) == 0) {
        *month = 5; *inputPtr += 3;
    } else if (strncmp(*inputPtr, "June", 4) == 0) {
        *month = 6; *inputPtr += 4;
    } else if (strncmp(*inputPtr, "July", 4) == 0) {
        *month = 7; *inputPtr += 4; 
    } else if (strncmp(*inputPtr, "August", 6) == 0) {
        *month = 8; *inputPtr += 6;
    } else if (strncmp(*inputPtr, "September", 9) == 0) {
        *month = 9; *inputPtr += 9;
    } else if (strncmp(*inputPtr, "October", 7) == 0) {
        *month = 10; *inputPtr += 7;
    } else if (strncmp(*inputPtr, "November", 8) == 0) {
        *month = 11; *inputPtr += 8;
    } else if (strncmp(*inputPtr, "December", 8) == 0) {
        *month = 12; *inputPtr += 8;
    }
}

// Helper function to check if a string is numeric
int isNumeric(const char *str) {
    while (*str) {
        if (!isdigit(*str++)) return 0;
    }
    return 1;
}

// Function to obtain today's date
void getCurrentDate(int *year, int *month, int *day) {
    // For simplification, we will statically define a date
    *year = 2023;
    *month = 10;
    *day = 1;
}

// Function to print formatted date
void printDate(int year, int month, int day) {
    printf("Parsed Date: %04d-%02d-%02d\n", year, month, day);
}