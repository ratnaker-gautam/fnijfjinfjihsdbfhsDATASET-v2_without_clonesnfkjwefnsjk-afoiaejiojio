//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STATUS_CODES 1024
#define LINE_LENGTH 256

// Struct to store status code and count
typedef struct {
    int status_code;
    int count;
} status_code_count;

status_code_count status_codes[MAX_STATUS_CODES];

int main(int argc, char *argv[]) {
    FILE *log_file;
    char line[LINE_LENGTH];
    char *token;
    int status_code;

    // Initialize all status codes to zero
    for (int i = 0; i < MAX_STATUS_CODES; i++) {
        status_codes[i].status_code = i;
        status_codes[i].count = 0;
    }

    if (argc != 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Process each line in the log file
    while (fgets(line, LINE_LENGTH, log_file) != NULL) {
        // Tokenize the line by space
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }

        // Convert status code from string to int
        status_code = atoi(token);

        // Increment the count of the status code
        if (status_code >= 0 && status_code < MAX_STATUS_CODES) {
            status_codes[status_code].count++;
        }

        token = strtok(NULL, " ");
    }

    fclose(log_file);

    // Print out the status codes and their counts
    printf("\nStatus Codes and their counts:\n");
    for (int i = 0; i < MAX_STATUS_CODES; i++) {
        if (status_codes[i].count > 0) {
            printf("%d : %d\n", status_codes[i].status_code, status_codes[i].count);
        }
    }

    return 0;
}