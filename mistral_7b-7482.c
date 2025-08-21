//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX_LINE_LENGTH 256

void reverse_string(char *str, int length) {
    int i, j;
    char temp;

    for (i = 0, j = length - 1; i < length / 2; ++i, --j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int is_keyword(char *str) {
    static char keywords[][10] = {"if", "else", "while", "int", "char", "float", "void"};

    int i;
    for (i = 0; i < sizeof(keywords) / sizeof(keywords[0]); ++i) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

void extract_metadata(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        ++line_number;

        if (line[0] == '/' && line[1] == '*') {
            size_t pos = strcspn(line, "\n");
            char *comment_start = line;
            char *comment_end;

            // Find the end of the comment.
            for (comment_end = comment_start; *comment_end != '\0' && *comment_end != '*' && *comment_end != '/'; ++comment_end);
            *comment_end = '\0'; // Null-terminate the comment.

            // Reverse the comment to make it "readable".
            size_t comment_length = comment_end - comment_start;
            reverse_string(comment_start, comment_length);

            // Check if the comment is a metadata keyword.
            if (is_keyword(comment_start)) {
                printf("Line %d: %s\n", line_number, comment_start);
            }

            // Move the file position indicator to the start of the next line.
            fseek(file, strlen(line), SEEK_CUR);
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    extract_metadata(file);
    fclose(file);

    return 0;
}