//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    char *format;
    Date (*parser)(const char *);
} DateConverter;

Date parse_yyyy_mm_dd(const char *str) {
    Date date;
    sscanf(str, "%04d-%02d-%02d", &date.year, &date.month, &date.day);
    return date;
}

Date parse_dd_mm_yyyy(const char *str) {
    Date date;
    sscanf(str, "%02d-%02d-%04d", &date.day, &date.month, &date.year);
    return date;
}

Date parse_mm_dd_yyyy(const char *str) {
    Date date;
    sscanf(str, "%02d-%02d-%04d", &date.month, &date.day, &date.year);
    return date;
}

DateConverter converters[] = {
    { "%Y-%m-%d", parse_yyyy_mm_dd },
    { "%d-%m-%Y", parse_dd_mm_yyyy },
    { "%m-%d-%Y", parse_mm_dd_yyyy },
};

int num_converters = sizeof(converters) / sizeof(converters[0]);

Date convert_date(const char *str) {
    for (int i = 0; i < num_converters; i++) {
        DateConverter converter = converters[i];
        if (strcmp(converter.format, str) == 0) {
            return converter.parser(str);
        }
    }
    return (Date){ -1, -1, -1 };
}

int main() {
    char buf[BUF_SIZE];
    while (1) {
        printf("Enter a date (yyyy-mm-dd, dd-mm-yyyy, or mm-dd-yyyy): ");
        fgets(buf, BUF_SIZE, stdin);
        buf[strcspn(buf, "\n")] = '\0';

        Date date = convert_date(buf);
        if (date.year == -1) {
            printf("Invalid date format.\n");
        } else {
            printf("Date: %04d-%02d-%02d\n", date.year, date.month, date.day);
        }
    }
    return 0;
}