//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <locale.h>

#define MAX_STRING_LENGTH 100
#define MAX_DATE_FORMATS 10
#define DATE_FORMAT_LENGTH 20

struct date_format {
    char *format;
    int length;
};

int main() {
    setlocale(LC_TIME, "");

    // Define date formats
    struct date_format date_formats[MAX_DATE_FORMATS] = {
        {"%A, %B %d, %Y", 27},
        {"%A, %d %B %Y", 26},
        {"%A %d %B %Y", 25},
        {"%d %B %Y", 16},
        {"%B %d, %Y", 21},
        {"%d/%m/%Y", 10},
        {"%m/%d/%Y", 10},
        {"%Y-%m-%d", 10},
        {"%Y.%m.%d", 10},
        {"%d-%m-%Y", 10}
    };

    int num_date_formats = sizeof(date_formats) / sizeof(struct date_format);

    printf("Enter a date string: ");
    char input_date[MAX_STRING_LENGTH];
    fgets(input_date, MAX_STRING_LENGTH, stdin);

    // Remove newline character from input
    input_date[strcspn(input_date, "\n")] = '\0';

    int input_date_length = strlen(input_date);

    // Check if input is a valid date
    struct tm input_tm;
    strptime(input_date, "%Y-%m-%d", &input_tm);

    // Loop through date formats and convert input date
    for (int i = 0; i < num_date_formats; i++) {
        strftime(input_date, MAX_STRING_LENGTH, date_formats[i].format, &input_tm);
        printf("%s\n", input_date);
    }

    return 0;
}