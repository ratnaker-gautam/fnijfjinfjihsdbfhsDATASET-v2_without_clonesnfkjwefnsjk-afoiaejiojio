//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ARRAY_SIZE 64

void print_dots(int num_dots) {
    for (int i = 0; i < num_dots; i++) {
        printf(".");
    }
}

void print_message(const char* message) {
    printf("%s\n", message);
}

int main() {
    char line[MAX_LINE_LENGTH];
    char message[MAX_ARRAY_SIZE];
    int num_dots = 0;
    int i = 0;

    // Read line from stdin
    printf("Enter a line: ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    // Tokenize line into words
    char* tokens[MAX_ARRAY_SIZE];
    int token_count = 0;
    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] == ' ' || line[i] == '\t') {
            tokens[token_count++] = line + i;
            while (line[i] == ' ' || line[i] == '\t') {
                i++;
            }
        }
    }
    tokens[token_count++] = line + i;

    // Generate message
    for (i = 0; i < token_count; i++) {
        if (i > 0) {
            message[i - 1] = ' ';
        }
        message[i] = tokens[i][0];
    }
    message[token_count] = '\0';

    // Print message with dots
    print_dots(token_count);
    print_message(message);

    // Wait for user input
    printf("Press enter to continue...");
    getchar();

    return 0;
}