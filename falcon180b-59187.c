//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Function to check if a string represents a valid date in the format dd/mm/yyyy
int is_valid_date(char* date_str) {
    int day, month, year;
    if (sscanf(date_str, "%d/%d/%d", &day, &month, &year)!= 3) {
        return 0; // Invalid format
    }
    if (day < 1 || day > 31) {
        return 0; // Invalid day
    }
    if (month < 1 || month > 12) {
        return 0; // Invalid month
    }
    if (year < 1000 || year > 9999) {
        return 0; // Invalid year
    }
    return 1; // Valid date
}

// Function to convert a date string to a Unix timestamp
time_t date_to_timestamp(char* date_str) {
    struct tm tm;
    strptime(date_str, "%d/%m/%Y", &tm);
    return mktime(&tm);
}

// Function to convert a Unix timestamp to a date string in the format dd/mm/yyyy
void timestamp_to_date(time_t timestamp, char* date_str) {
    struct tm tm;
    localtime_r(&timestamp, &tm);
    strftime(date_str, 11, "%d/%m/%Y", &tm);
}

// Function to convert a date string to a human-readable format
void date_to_human_readable(char* date_str) {
    char day_str[3], month_str[3];
    strncpy(day_str, date_str, 2);
    day_str[2] = '\0';
    strncpy(month_str, date_str + 3, 2);
    month_str[2] = '\0';
    printf("%s %s, %s\n", day_str, month_str, date_str + 6);
}

int main() {
    char input_date[11];
    char output_date[11];
    int choice;

    do {
        printf("Enter a date in the format dd/mm/yyyy: ");
        scanf("%s", input_date);
        if (!is_valid_date(input_date)) {
            printf("Invalid date format\n");
            continue;
        }
        printf("Choose an output format:\n");
        printf("1. Unix timestamp\n");
        printf("2. Human-readable format\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            time_t timestamp = date_to_timestamp(input_date);
            printf("Unix timestamp: %ld\n", timestamp);
            break;
        case 2:
            date_to_human_readable(input_date);
            break;
        default:
            printf("Invalid output format\n");
        }
    } while (1);

    return 0;
}