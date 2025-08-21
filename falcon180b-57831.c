//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 80
#define MAX_TEXT_LENGTH 1000

int main() {
    char text[MAX_TEXT_LENGTH];
    char line[MAX_LINE_LENGTH];
    int i, j;

    // Prompt user for input
    printf("Enter a message to convert to ASCII art:\n");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Remove trailing newline character
    text[strcspn(text, "\n")] = '\0';

    // Convert text to uppercase
    for (i = 0; i < strlen(text); i++) {
        text[i] = toupper(text[i]);
    }

    // Calculate number of lines needed to display ASCII art
    int num_lines = (int) (strlen(text) / MAX_LINE_LENGTH) + 1;

    // Loop through each line of text and convert to ASCII art
    for (i = 0; i < num_lines; i++) {
        int line_length = strlen(text);
        if (i == num_lines - 1) {
            line_length = strlen(text) % MAX_LINE_LENGTH;
        }
        strncpy(line, &text[i * MAX_LINE_LENGTH], line_length);
        line[MAX_LINE_LENGTH - 1] = '\0';

        // Convert line to uppercase
        for (j = 0; j < strlen(line); j++) {
            line[j] = toupper(line[j]);
        }

        // Convert line to ASCII art
        int spaces = (MAX_LINE_LENGTH - strlen(line)) / 2;
        int center = spaces + strlen(line) / 2;
        for (j = 0; j < spaces; j++) {
            printf(" ");
        }
        printf("%s\n", line);
        for (j = 0; j < spaces; j++) {
            printf(" ");
        }
    }

    return 0;
}