//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 80
#define MAX_INDENT_LEVEL 100

typedef struct {
    char *text;
    int indent_level;
} Line;

void print_line(Line line) {
    for (int i = 0; i < line.indent_level; i++) {
        printf(" ");
    }
    printf("%s", line.text);
}

void indent(int level) {
    for (int i = 0; i < level; i++) {
        printf(" ");
    }
}

int main() {
    FILE *file = fopen("example.html", "r");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    Line current_line = {.text = "",.indent_level = 0};
    Line previous_line = {.text = "",.indent_level = 0};

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (line[0] == '<') {
            if (strstr(line, "</") == NULL) {
                current_line.text = line;
                current_line.indent_level = previous_line.indent_level + 1;
            }
        } else if (line[0] == '>') {
            if (strstr(line, "</") == NULL) {
                current_line.text = line;
                current_line.indent_level = previous_line.indent_level - 1;
            }
        } else {
            current_line.text = line;
            current_line.indent_level = previous_line.indent_level;
        }

        if (previous_line.text!= "" && current_line.text!= "") {
            if (current_line.indent_level > previous_line.indent_level) {
                printf("\n");
                for (int i = previous_line.indent_level; i < current_line.indent_level; i++) {
                    indent(i);
                    printf(" ");
                }
            } else if (current_line.indent_level < previous_line.indent_level) {
                for (int i = previous_line.indent_level; i > current_line.indent_level; i--) {
                    printf("\n");
                    indent(i);
                }
            }

            print_line(current_line);
        }

        previous_line = current_line;
    }

    fclose(file);
    return 0;
}