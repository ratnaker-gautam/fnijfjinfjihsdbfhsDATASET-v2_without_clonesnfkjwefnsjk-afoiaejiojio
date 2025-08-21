//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100 // maximum length of input
#define MAX_CHARS 1000 // maximum number of characters allowed in input
#define MAX_LINES 1000 // maximum number of lines allowed in input

int is_valid_input(char *input) {
    int i;
    for (i = 0; input[i]!= '\0'; i++) {
        if (!isalnum(input[i])) {
            return 0;
        }
    }
    return 1;
}

char *sanitize_input(char *input) {
    int i, j = 0;
    char sanitized_input[MAX_LENGTH];
    for (i = 0; input[i]!= '\0'; i++) {
        if (isalnum(input[i])) {
            sanitized_input[j++] = tolower(input[i]);
        }
    }
    sanitized_input[j] = '\0';
    return strdup(sanitized_input);
}

int main() {
    char input[MAX_LENGTH];
    char *sanitized_input;
    int num_lines = 0;
    int num_chars = 0;
    FILE *file;
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    while (fgets(input, MAX_LENGTH, file)!= NULL) {
        num_lines++;
        num_chars += strlen(input);
        sanitized_input = sanitize_input(input);
        printf("%s", sanitized_input);
        free(sanitized_input);
    }
    fclose(file);
    printf("\nTotal lines: %d\nTotal characters: %d\n", num_lines, num_chars);
    return 0;
}