//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

struct date {
    int day;
    int month;
    int year;
};

int is_valid_date(int day, int month, int year) {
    if (day < 1 || day > 31) {
        return 0;
    }

    if (month < 1 || month > 12) {
        return 0;
    }

    if (year < 1000 || year > 9999) {
        return 0;
    }

    return 1;
}

char* convert_date_to_string(struct date date) {
    char* buffer = malloc(MAX_LENGTH);
    snprintf(buffer, MAX_LENGTH, "%d-%02d-%04d", date.day, date.month, date.year);
    return buffer;
}

struct date parse_date_string(char* input) {
    struct date date = {0};
    char* token = strtok(input, "-");
    if (token == NULL) {
        return date;
    }

    date.day = atoi(token);

    token = strtok(NULL, "-");
    if (token == NULL) {
        return date;
    }

    date.month = atoi(token);

    token = strtok(NULL, "-");
    if (token == NULL) {
        return date;
    }

    date.year = atoi(token);

    return date;
}

int main() {
    char input[MAX_LENGTH];
    struct date date;

    printf("Enter a date in DD-MM-YYYY format: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    date = parse_date_string(input);

    if (!is_valid_date(date.day, date.month, date.year)) {
        printf("Invalid date.\n");
        return 1;
    }

    char* output = convert_date_to_string(date);
    printf("Converted date: %s\n", output);

    free(output);

    return 0;
}