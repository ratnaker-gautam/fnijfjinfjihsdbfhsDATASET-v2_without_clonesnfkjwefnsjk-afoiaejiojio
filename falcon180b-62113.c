//Falcon-180B DATASET v1.0 Category: Error handling ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_ERRORS 10

int num_errors = 0;
char error_messages[MAX_NUM_ERRORS][100];

void handle_error(int line_num, char *message) {
    if (num_errors >= MAX_NUM_ERRORS) {
        printf("Error: Too many errors. Exiting program.\n");
        exit(1);
    }
    sprintf(error_messages[num_errors], "Error at line %d: %s", line_num, message);
    num_errors++;
}

int main() {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char *filename = "example.txt";
    int line_num = 1;
    input_file = fopen(filename, "r");
    if (input_file == NULL) {
        handle_error(line_num, "Could not open file");
        return 1;
    }
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        line_num++;
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (strlen(token) > MAX_LINE_LENGTH) {
                handle_error(line_num, "Line too long");
                return 1;
            }
            token = strtok(NULL, " ");
        }
    }
    fclose(input_file);
    if (num_errors > 0) {
        for (int i = 0; i < num_errors; i++) {
            printf("%s\n", error_messages[i]);
        }
        return 1;
    } else {
        printf("No errors found.\n");
        return 0;
    }
}