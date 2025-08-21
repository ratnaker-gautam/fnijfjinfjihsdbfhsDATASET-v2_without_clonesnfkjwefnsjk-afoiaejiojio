//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 80

void print_ascii_art(const char *text) {
    int char_count = 0;
    int line_count = 1;
    char current_char = text[0];
    int current_char_count = 1;
    int max_char_count = 0;
    int max_line_count = 1;
    int line_length = 0;

    while (text[char_count]) {
        if (isalpha(text[char_count])) {
            current_char = tolower(text[char_count]);
            current_char_count++;
        } else if (text[char_count] == '\n') {
            line_count++;
            line_length = 0;
        } else {
            line_length++;
        }

        char_count++;

        if (line_length >= MAX_LINE_LENGTH) {
            printf("\n");
            line_length = 0;
            line_count++;
        }
    }

    if (line_count > max_line_count) {
        max_line_count = line_count;
    }

    if (current_char_count > max_char_count) {
        max_char_count = current_char_count;
    }

    printf("\nCharacter count: %d\n", current_char_count);
    printf("Line count: %d\n", line_count);
    printf("Max character count: %d\n", max_char_count);
    printf("Max line count: %d\n", max_line_count);
}

int main() {
    char text[1000];
    printf("Enter some text: ");
    fgets(text, sizeof(text), stdin);

    print_ascii_art(text);

    return 0;
}