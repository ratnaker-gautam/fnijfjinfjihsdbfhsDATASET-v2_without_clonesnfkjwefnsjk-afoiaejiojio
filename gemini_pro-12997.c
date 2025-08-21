//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

typedef struct {
    char *line;
    int length;
} Line;

typedef struct {
    Line *lines;
    int num_lines;
} Document;

Document *document_new() {
    Document *document = malloc(sizeof(Document));
    document->lines = NULL;
    document->num_lines = 0;
    return document;
}

void document_free(Document *document) {
    for (int i = 0; i < document->num_lines; i++) {
        free(document->lines[i].line);
    }
    free(document->lines);
    free(document);
}

int document_load_from_file(Document *document, char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        document_add_line(document, line);
    }

    fclose(file);
    return 0;
}

void document_add_line(Document *document, char *line) {
    document->lines = realloc(document->lines, (document->num_lines + 1) * sizeof(Line));
    document->lines[document->num_lines].line = strdup(line);
    document->lines[document->num_lines].length = strlen(line);
    document->num_lines++;
}

void document_beautify(Document *document) {
    for (int i = 0; i < document->num_lines; i++) {
        Line *line = &document->lines[i];
        
        // Remove leading and trailing whitespace.
        while (line->length > 0 && isspace(line->line[line->length - 1])) {
            line->line[line->length - 1] = '\0';
            line->length--;
        }
        while (line->length > 0 && isspace(line->line[0])) {
            line->line = &line->line[1];
            line->length--;
        }
        
        // Indent the line.
        int indent = 0;
        for (int j = 0; j < line->length; j++) {
            if (line->line[j] == '{') {
                indent++;
            } else if (line->line[j] == '}') {
                indent--;
            }
        }
        for (int j = 0; j < indent; j++) {
            line->line = &line->line[1];
            line->length--;
        }
    }
}

void document_print(Document *document) {
    for (int i = 0; i < document->num_lines; i++) {
        printf("%s", document->lines[i].line);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Document *document = document_new();
    if (document_load_from_file(document, argv[1]) != 0) {
        printf("Error loading file: %s\n", argv[1]);
        document_free(document);
        return 1;
    }

    document_beautify(document);
    document_print(document);

    document_free(document);
    return 0;
}