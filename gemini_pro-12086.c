//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: authentic
/*
 * Date Converter
 *
 * This program converts a date from one format to another.
 *
 * Usage:
 *   date_converter <input_date> <input_format> <output_format>
 *
 * Example:
 *   date_converter "2023-02-13" "%Y-%m-%d" "%d-%b-%Y"
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the input and output date formats.
#define INPUT_FORMAT "%Y-%m-%d"
#define OUTPUT_FORMAT "%d-%b-%Y"

// Define the months of the year.
char *months[] = {
    "January",
    "February",
    "March",
    "April",
    "May",
    "June",
    "July",
    "August",
    "September",
    "October",
    "November",
    "December"
};

// Define the days of the week.
char *days[] = {
    "Sunday",
    "Monday",
    "Tuesday",
    "Wednesday",
    "Thursday",
    "Friday",
    "Saturday"
};

// Parse the input date.
struct tm parse_date(char *date, char *format) {
    struct tm tm;
    strptime(date, format, &tm);
    return tm;
}

// Format the output date.
char *format_date(struct tm tm, char *format) {
    char *buffer = malloc(100);
    strftime(buffer, 100, format, &tm);
    return buffer;
}

// Convert the input date to the output format.
char *convert_date(char *input_date, char *input_format, char *output_format) {
    struct tm tm = parse_date(input_date, input_format);
    char *output_date = format_date(tm, output_format);
    return output_date;
}

// Print the usage information.
void print_usage() {
    printf("Usage: date_converter <input_date> <input_format> <output_format>\n");
    printf("Example: date_converter \"2023-02-13\" \"%Y-%m-%d\" \"%d-%b-%Y\"\n");
}

// Main function.
int main(int argc, char *argv[]) {
    // Check the number of arguments.
    if (argc != 4) {
        print_usage();
        return 1;
    }

    // Get the input date, input format, and output format.
    char *input_date = argv[1];
    char *input_format = argv[2];
    char *output_format = argv[3];

    // Convert the input date to the output format.
    char *output_date = convert_date(input_date, input_format, output_format);

    // Print the output date.
    printf("%s\n", output_date);

    // Free the memory allocated for the output date.
    free(output_date);

    return 0;
}