//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: minimalist
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define VALID_DATE_STR_FORMAT "%Y-%m-%d"
#define BUFFER_SIZE 128

int main(int argc, char** argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <date-string>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char* date_str = argv[1];

    // Set locale to ensure consistent date parsing
    setlocale(LC_ALL, "en_US.UTF-8");

    // Allocate memory for the time structure
    struct tm* time_struct = malloc(sizeof(struct tm));

    // Attempt to parse the date string into a time structure
    if (strptime(date_str, VALID_DATE_STR_FORMAT, time_struct) == NULL) {
        fprintf(stderr, "Invalid date string: %s\n", date_str);
        free(time_struct);
        return EXIT_FAILURE;
    }

    // Convert the time structure to a time_t value
    time_t epoch_time = mktime(time_struct);

    // Check for errors in mktime()
    if (epoch_time == -1) {
        perror("mktime");
        free(time_struct);
        return EXIT_FAILURE;
    }

    // Print the epoch time
    printf("Epoch time: %ld\n", epoch_time);

    // Convert the epoch time back to a date string
    char date_str_converted[BUFFER_SIZE];
    strftime(date_str_converted, BUFFER_SIZE, VALID_DATE_STR_FORMAT, time_struct);

    // Print the converted date string
    printf("Converted date string: %s\n", date_str_converted);

    // Free the allocated memory
    free(time_struct);
    return EXIT_SUCCESS;
}