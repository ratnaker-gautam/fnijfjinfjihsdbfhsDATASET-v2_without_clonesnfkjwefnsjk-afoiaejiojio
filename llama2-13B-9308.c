//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ARRAY_SIZE 100

// Function to read a line from the user and store it in an array
void read_line(char *line, int max_line_length) {
    printf("Enter a line: ");
    fgets(line, max_line_length, stdin);
}

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to print a poem
void print_poem(char *poem, int num_lines) {
    int i;

    for (i = 0; i < num_lines; i++) {
        printf("%s\n", poem);
        reverse_string(poem);
    }
}

int main() {
    char poem[MAX_LINE_LENGTH];
    char line[MAX_LINE_LENGTH];
    int num_lines = 0;

    // Read lines from the user until they enter a line with no more than 5 words
    while (1) {
        read_line(line, MAX_LINE_LENGTH);
        if (strlen(line) > 5) {
            num_lines++;
            strcat(poem, line);
            strcat(poem, "\n");
        }
    }

    // Print the poem
    print_poem(poem, num_lines);

    return 0;
}