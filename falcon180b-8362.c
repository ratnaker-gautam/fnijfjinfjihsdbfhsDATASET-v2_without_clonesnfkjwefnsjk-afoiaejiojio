//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// Function to remove leading and trailing whitespaces
void trim(char* str) {
    int i, j;
    for (i = 0; i < strlen(str); i++) {
        if (!isspace(str[i])) {
            break;
        }
    }
    for (j = strlen(str) - 1; j >= 0; j--) {
        if (!isspace(str[j])) {
            str[j + 1] = '\0';
            break;
        }
    }
}

// Function to check if a string is a valid tag name
int is_valid_tag_name(char* tag) {
    int i;
    for (i = 0; i < strlen(tag); i++) {
        if (!isalpha(tag[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to print an HTML tag
void print_tag(FILE* output, char* tag, int is_self_closing) {
    fprintf(output, "<%s", tag);
    if (is_self_closing) {
        fprintf(output, " />");
    } else {
        fprintf(output, ">");
    }
}

// Function to close an HTML tag
void close_tag(FILE* output, char* tag) {
    fprintf(output, "</%s>", tag);
}

// Function to format HTML code
void format_html(FILE* input, FILE* output) {
    char line[1024];
    char* tag_start = NULL;
    char* tag_end = NULL;
    int in_tag = 0;
    while (fgets(line, sizeof(line), input)!= NULL) {
        trim(line);
        if (strlen(line) == 0) {
            fprintf(output, "\n");
            continue;
        }
        if (line[0] == '<') {
            in_tag = 1;
            tag_start = line;
            tag_end = strchr(tag_start, '>');
            if (tag_end == NULL) {
                // Invalid HTML, ignore this line
                continue;
            }
            *tag_end = '\0';
            fprintf(output, "%s", tag_start);
            tag_start = tag_end + 1;
        } else {
            in_tag = 0;
            fprintf(output, "%s", line);
        }
    }
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }
    FILE* input = fopen(argv[1], "r");
    if (input == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        return 1;
    }
    FILE* output = fopen(argv[2], "w");
    if (output == NULL) {
        fprintf(stderr, "Error: Could not open output file.\n");
        fclose(input);
        return 1;
    }
    format_html(input, output);
    fclose(input);
    fclose(output);
    return 0;
}