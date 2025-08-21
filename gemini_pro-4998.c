//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

Date* create_date(int day, int month, int year) {
    Date* date = malloc(sizeof(Date));
    if (date == NULL) {
        return NULL;
    }

    date->day = day;
    date->month = month;
    date->year = year;

    return date;
}

void destroy_date(Date* date) {
    free(date);
}

int is_valid_date(Date* date) {
    if (date == NULL) {
        return 0;
    }

    if (date->day < 1 || date->day > 31) {
        return 0;
    }

    if (date->month < 1 || date->month > 12) {
        return 0;
    }

    if (date->year < 1) {
        return 0;
    }

    return 1;
}

char* convert_date_to_string(Date* date) {
    if (!is_valid_date(date)) {
        return NULL;
    }

    char* date_string = malloc(11);
    if (date_string == NULL) {
        return NULL;
    }

    sprintf(date_string, "%02d/%02d/%04d", date->day, date->month, date->year);

    return date_string;
}

int main() {
    Date* date = create_date(1, 1, 2023);
    if (date == NULL) {
        fprintf(stderr, "Error: Could not create date.\n");
        return EXIT_FAILURE;
    }

    if (!is_valid_date(date)) {
        fprintf(stderr, "Error: Date is not valid.\n");
        destroy_date(date);
        return EXIT_FAILURE;
    }

    char* date_string = convert_date_to_string(date);
    if (date_string == NULL) {
        fprintf(stderr, "Error: Could not convert date to string.\n");
        destroy_date(date);
        return EXIT_FAILURE;
    }

    printf("Date: %s\n", date_string);

    free(date_string);
    destroy_date(date);

    return EXIT_SUCCESS;
}