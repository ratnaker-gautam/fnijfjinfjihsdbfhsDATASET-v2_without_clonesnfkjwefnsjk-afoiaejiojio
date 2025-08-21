//Falcon2-11B DATASET v1.0 Category: Natural Language Date Converter ; Style: multivariable
#include <stdio.h>
#include <string.h>

// Function to parse a date string into its components
int parseDate(char *dateStr) {
    char *endPtr = NULL;
    int day = strtol(dateStr, &endPtr, 10);
    if (*endPtr!= '\0') {
        return 0;  // Invalid date format
    }

    int month = strtol(++endPtr, &endPtr, 10);
    if (*endPtr!= '\0') {
        return 0;  // Invalid date format
    }

    int year = strtol(++endPtr, &endPtr, 10);
    if (*endPtr!= '\0') {
        return 0;  // Invalid date format
    }

    return day * 10000 + month * 100 + year;
}

// Function to format a date as a string
char *formatDate(int dateVal, char *formatStr) {
    char *endPtr = NULL;
    int day = dateVal / 10000;
    int month = (dateVal % 10000) / 100;
    int year = dateVal % 100;

    if (formatStr[0] == 'D') {
        strcpy(formatStr, "%02d/%02d/%04d");
    } else if (formatStr[0] == 'M') {
        strcpy(formatStr, "%02d/%02d/%d");
    } else if (formatStr[0] == 'Y') {
        strcpy(formatStr, "%d/%d/%d");
    } else {
        strcpy(formatStr, "%d-%d-%d");
    }

    return formatStr;
}

int main() {
    char *inputStr = "12/31/2022";
    int dateVal = parseDate(inputStr);
    if (dateVal!= 0) {
        char *formatStr = "D";
        char *outputStr = formatDate(dateVal, formatStr);
        printf("Formatted date: %s\n", outputStr);
    } else {
        printf("Invalid date format\n");
    }

    return 0;
}