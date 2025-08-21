//Falcon-180B DATASET v1.0 Category: Error handling ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_ERROR_MESSAGES 100

typedef struct {
    char *message;
    int line_number;
} ErrorMessage;

int main() {
    FILE *input_file = fopen("example.txt", "r");
    if (input_file == NULL) {
        printf("Error: Unable to open input file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 1;
    ErrorMessage error_messages[MAX_ERROR_MESSAGES];
    int num_errors = 0;

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        int i = 0;
        while (line[i]!= '\0') {
            if (line[i] == ';') {
                if (i > 0 && line[i-1] == '\\') {
                    i++;
                } else {
                    error_messages[num_errors].message = "Unexpected semicolon on line %d.\n";
                    error_messages[num_errors].line_number = line_number;
                    num_errors++;
                }
            }
            i++;
        }
        line_number++;
    }

    fclose(input_file);

    if (num_errors > 0) {
        for (int i = 0; i < num_errors; i++) {
            printf("%s", error_messages[i].message);
        }
        return 1;
    } else {
        printf("No errors found.\n");
        return 0;
    }
}