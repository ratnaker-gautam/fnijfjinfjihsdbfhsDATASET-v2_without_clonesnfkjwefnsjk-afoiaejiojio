//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_INPUT_SIZE 1024
#define SANITIZED_INPUT_SIZE 128

bool is_suspicious_character(char c) {
    return (isalnum(c) || c == ' ' || c == '\t' || c == '.' || c == ',' || c == ';' || c == ':' || c == '!' || c == '?' || c == '(' || c == ')' || c == '{' || c == '}' || c == '[' || c == ']' || c == '<' || c == '>' || c == '|' || c == '\\' || c == '/' || c == '&' || c == '*' || c == '\'' || c == '`');
}

char *sanitize_input(char *input, int size) {
    int index = 0;
    int i;

    if (size > MAX_INPUT_SIZE) {
        fprintf(stderr, "Input too long\n");
        exit(1);
    }

    for (i = 0; i < size && input[i] != '\0'; i++) {
        if (is_suspicious_character(input[i])) {
            if (index >= SANITIZED_INPUT_SIZE) {
                fprintf(stderr, "Sanitized input too long\n");
                exit(1);
            }
            input[index++] = input[i];
        }
    }

    input[index] = '\0';

    return input;
}

void process_input(char *input) {
    int fd;
    char filename[SANITIZED_INPUT_SIZE];

    strcpy(filename, input);

    if ((fd = open(filename, O_RDONLY)) < 0) {
        perror("Error opening file");
        exit(1);
    }

    char buffer[1024];
    int bytes_read;

    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        printf("%s", buffer);
    }

    close(fd);
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter a filename, Sherlock: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = '\0';

    sanitize_input(input, strlen(input));

    process_input(input);

    return 0;
}