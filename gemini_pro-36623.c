//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_DATE_LEN 256

enum {
    DATE_FORMAT_UNKNOWN,
    DATE_FORMAT_MMDDYYYY,
    DATE_FORMAT_DDMMYYYY,
    DATE_FORMAT_YYYYMMDD
};

struct Date {
    int day;
    int month;
    int year;
};

struct DateConverter {
    int (*parse_date)(const char *date_str, struct Date *date);
    char *(*format_date)(const struct Date *date);
};

int parse_date_mmddyyyy(const char *date_str, struct Date *date) {
    int success = sscanf(date_str, "%02d/%02d/%04d", &date->month, &date->day, &date->year);
    return success == 3;
}

int parse_date_ddmmyyyy(const char *date_str, struct Date *date) {
    int success = sscanf(date_str, "%02d/%02d/%04d", &date->day, &date->month, &date->year);
    return success == 3;
}

int parse_date_yyyymmdd(const char *date_str, struct Date *date) {
    int success = sscanf(date_str, "%04d-%02d-%02d", &date->year, &date->month, &date->day);
    return success == 3;
}

char *format_date_mmddyyyy(const struct Date *date) {
    char *date_str = malloc(MAX_DATE_LEN);
    if (!date_str) return NULL;
    snprintf(date_str, MAX_DATE_LEN, "%02d/%02d/%04d", date->month, date->day, date->year);
    return date_str;
}

char *format_date_ddmmyyyy(const struct Date *date) {
    char *date_str = malloc(MAX_DATE_LEN);
    if (!date_str) return NULL;
    snprintf(date_str, MAX_DATE_LEN, "%02d/%02d/%04d", date->day, date->month, date->year);
    return date_str;
}

char *format_date_yyyymmdd(const struct Date *date) {
    char *date_str = malloc(MAX_DATE_LEN);
    if (!date_str) return NULL;
    snprintf(date_str, MAX_DATE_LEN, "%04d-%02d-%02d", date->year, date->month, date->day);
    return date_str;
}

int detect_date_format(const char *date_str) {
    if (date_str[2] == '/' && date_str[5] == '/') {
        return DATE_FORMAT_MMDDYYYY;
    } else if (date_str[2] == '.' && date_str[5] == '.') {
        return DATE_FORMAT_DDMMYYYY;
    } else if (date_str[4] == '-' && date_str[7] == '-') {
        return DATE_FORMAT_YYYYMMDD;
    }
    return DATE_FORMAT_UNKNOWN;
}

struct DateConverter create_date_converter(int date_format) {
    struct DateConverter converter;
    switch (date_format) {
        case DATE_FORMAT_MMDDYYYY:
            converter.parse_date = parse_date_mmddyyyy;
            converter.format_date = format_date_mmddyyyy;
            break;
        case DATE_FORMAT_DDMMYYYY:
            converter.parse_date = parse_date_ddmmyyyy;
            converter.format_date = format_date_ddmmyyyy;
            break;
        case DATE_FORMAT_YYYYMMDD:
            converter.parse_date = parse_date_yyyymmdd;
            converter.format_date = format_date_yyyymmdd;
            break;
        default:
            converter.parse_date = NULL;
            converter.format_date = NULL;
            break;
    }
    return converter;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: date_converter <date_string> <destination_format>\n");
        printf("Supported date formats: MM/DD/YYYY, DD/MM/YYYY, YYYY-MM-DD\n");
        printf("Supported destination formats: MM/DD/YYYY, DD/MM/YYYY, YYYY-MM-DD\n");
        return -1;
    }

    char *date_str = argv[1];
    char *destination_format = argv[2];

    int date_format = detect_date_format(date_str);
    if (date_format == DATE_FORMAT_UNKNOWN) {
        printf("Invalid date format\n");
        return -1;
    }

    struct Date date;
    struct DateConverter converter = create_date_converter(date_format);
    if (!converter.parse_date) {
        printf("Invalid destination format\n");
        return -1;
    }

    if (!converter.parse_date(date_str, &date)) {
        printf("Invalid date string\n");
        return -1;
    }

    char *formatted_date = converter.format_date(&date);
    if (!formatted_date) {
        printf("Failed to format date\n");
        return -1;
    }

    printf("Formatted date: %s\n", formatted_date);
    free(formatted_date);
    return 0;
}