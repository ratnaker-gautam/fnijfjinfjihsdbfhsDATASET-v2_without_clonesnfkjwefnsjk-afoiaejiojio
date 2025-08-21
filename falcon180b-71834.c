//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_LINE_COUNT 1000

typedef struct {
    char* text;
    int color;
} TextLine;

void generate_ascii_art(TextLine lines[], int line_count) {
    int max_line_length = 0;
    for (int i = 0; i < line_count; i++) {
        int length = strlen(lines[i].text);
        if (length > max_line_length) {
            max_line_length = length;
        }
    }

    for (int i = 0; i < line_count; i++) {
        int padding = (max_line_length - strlen(lines[i].text)) / 2;
        printf("%*s%s\n", padding, "", lines[i].text);
    }
}

int main() {
    TextLine lines[MAX_LINE_COUNT];
    int line_count = 0;

    char input[MAX_LINE_LENGTH];
    while (fgets(input, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (line_count >= MAX_LINE_COUNT) {
            printf("Error: Too many lines.\n");
            exit(1);
        }

        TextLine* current_line = &lines[line_count];
        current_line->text = strdup(input);
        current_line->color = rand() % 8;
        line_count++;
    }

    generate_ascii_art(lines, line_count);

    for (int i = 0; i < line_count; i++) {
        free(lines[i].text);
    }

    return 0;
}