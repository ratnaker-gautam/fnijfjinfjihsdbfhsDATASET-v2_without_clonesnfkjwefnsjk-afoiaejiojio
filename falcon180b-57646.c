//Falcon-180B DATASET v1.0 Category: File handling ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *filename;
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int line_number;
} FileContext;

void initialize_file_context(FileContext *context, const char *filename) {
    context->filename = strdup(filename);
    context->file = fopen(filename, "r");
    if (context->file == NULL) {
        printf("Error opening file '%s'\n", filename);
        exit(1);
    }
    context->line_number = 1;
}

void destroy_file_context(FileContext *context) {
    if (context->file!= NULL) {
        fclose(context->file);
    }
    free(context->filename);
}

int read_line(FileContext *context) {
    char c;
    int i = 0;
    while ((c = fgetc(context->file))!= EOF) {
        if (i < MAX_LINE_LENGTH) {
            context->line[i++] = c;
        }
    }
    context->line[i] = '\0';
    return i;
}

int main() {
    FileContext context;
    char *word = "example";
    int word_length = strlen(word);
    int line_length;

    initialize_file_context(&context, "example.txt");

    while ((line_length = read_line(&context)) > 0) {
        char *line = context.line;
        int i = 0;
        while ((i = strstr(line, word))!= -1) {
            line[i] = '\0';
            printf("Found '%s' on line %d\n", word, context.line_number);
            line += i + word_length;
        }
        printf("Line %d: %s\n", context.line_number, context.line);
        context.line_number++;
    }

    destroy_file_context(&context);

    return 0;
}