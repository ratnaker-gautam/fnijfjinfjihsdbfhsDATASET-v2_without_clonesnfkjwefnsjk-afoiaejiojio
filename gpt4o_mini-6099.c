//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define BUFFER_SIZE 100

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int parse_date(const char *input, int *day, int *month, int *year) {
    char buffer[BUFFER_SIZE];
    strncpy(buffer, input, BUFFER_SIZE - 1);
    buffer[BUFFER_SIZE - 1] = '\0';
    
    to_lowercase(buffer);

    char *token = strtok(buffer, " ");
    while (token != NULL) {
        if (strcmp(token, "today") == 0) {
            time_t t = time(NULL);
            struct tm tm = *localtime(&t);
            *day = tm.tm_mday;
            *month = tm.tm_mon + 1; // tm_mon is 0-11
            *year = tm.tm_year + 1900; // tm_year is years since 1900
            return 1;
        } else if (strcmp(token, "tomorrow") == 0) {
            time_t t = time(NULL) + 86400; // Add 1 day in seconds
            struct tm tm = *localtime(&t);
            *day = tm.tm_mday;
            *month = tm.tm_mon + 1;
            *year = tm.tm_year + 1900;
            return 1;
        } else if (sscanf(token, "%d", day) == 1) {
            token = strtok(NULL, " ");
            if (sscanf(token, "%d", month) == 1) {
                token = strtok(NULL, " ");
                if (sscanf(token, "%d", year) == 1) {
                    return 1;
                }
            }
        }
        token = strtok(NULL, " ");
    }
    return 0; // Parsing failed
}

void print_date(int day, int month, int year) {
    printf("Converted date: %02d/%02d/%04d\n", day, month, year);
}

int main() {
    char input[BUFFER_SIZE];
    int day, month, year;

    printf("Enter a natural language date (e.g., 'today', 'tomorrow' or '12 4 2023'): ");
    if (fgets(input, BUFFER_SIZE, stdin) != NULL) {
        input[strcspn(input, "\n")] = '\0'; // Remove trailing newline

        if (parse_date(input, &day, &month, &year)) {
            print_date(day, month, year);
        } else {
            printf("Error: Could not parse the date. Please try again.\n");
        }
    } else {
        printf("Error: Input failed. Please try again.\n");
    }
    return 0;
}