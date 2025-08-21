//Falcon-180B DATASET v1.0 Category: Text processing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 512

typedef struct {
    char *text;
    size_t length;
} Text;

Text *read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    Text *text = NULL;

    if (file!= NULL) {
        char line[MAX_LINE_LENGTH];
        size_t length = 0;

        while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
            length += strlen(line);
        }

        text = malloc(sizeof(Text));
        if (text == NULL) {
            fprintf(stderr, "Out of memory\n");
            exit(EXIT_FAILURE);
        }

        text->text = malloc(length + 1);
        if (text->text == NULL) {
            fprintf(stderr, "Out of memory\n");
            exit(EXIT_FAILURE);
        }

        rewind(file);
        length = 0;

        while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
            strcat(text->text, line);
            length += strlen(line);
        }

        text->length = length;
        fclose(file);
    }

    return text;
}

void process_text(Text *text) {
    char *word = strtok(text->text, " ");
    while (word!= NULL) {
        printf("%s\n", word);
        word = strtok(NULL, " ");
    }
}

void free_text(Text *text) {
    free(text->text);
    free(text);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    Text *text = read_file(argv[1]);
    if (text!= NULL) {
        process_text(text);
        free_text(text);
    }

    return 0;
}