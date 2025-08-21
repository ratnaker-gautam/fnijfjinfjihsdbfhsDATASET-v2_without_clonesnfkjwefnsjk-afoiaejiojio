//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

typedef struct {
    char *buffer;
    int length;
} Line;

typedef struct {
    int num_lines;
    Line lines[MAX_NUM_LINES];
} Text;

void add_line(Text *text, char *line) {
    if (text->num_lines >= MAX_NUM_LINES) {
        printf("Error: Too many lines.\n");
        return;
    }
    int length = strlen(line);
    if (length >= MAX_LINE_LENGTH) {
        printf("Error: Line too long.\n");
        return;
    }
    Line new_line = {strdup(line), length};
    text->lines[text->num_lines++] = new_line;
}

void print_text(Text *text) {
    for (int i = 0; i < text->num_lines; i++) {
        printf("%s\n", text->lines[i].buffer);
    }
}

int main() {
    Text text = {0};
    char input[MAX_LINE_LENGTH];
    while (fgets(input, MAX_LINE_LENGTH, stdin)!= NULL) {
        char *line = strtok(input, "\n");
        while (line!= NULL) {
            add_line(&text, line);
            line = strtok(NULL, "\n");
        }
    }
    print_text(&text);
    for (int i = 0; i < text.num_lines; i++) {
        free(text.lines[i].buffer);
    }
    return 0;
}