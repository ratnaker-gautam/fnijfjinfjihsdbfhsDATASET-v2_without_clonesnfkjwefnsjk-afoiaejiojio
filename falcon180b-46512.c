//Falcon-180B DATASET v1.0 Category: File handling ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *filename;
    FILE *file;
    int line_number;
} FileContext;

void open_file(FileContext *context, char *filename) {
    context->filename = filename;
    context->file = fopen(filename, "r");
    if (context->file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }
    context->line_number = 1;
}

int read_line(FileContext *context, char *buffer) {
    int ch = fgetc(context->file);
    int length = 0;

    if (ch == EOF) {
        return 0;
    }

    while (ch!= '\n' && length < MAX_LINE_LENGTH) {
        buffer[length++] = ch;
        ch = fgetc(context->file);
    }

    if (length == MAX_LINE_LENGTH) {
        printf("Error: Line too long in file %s\n", context->filename);
        exit(1);
    }

    buffer[length] = '\0';
    context->line_number++;

    return length;
}

void print_line(FileContext *context, char *buffer) {
    printf("%d: %s", context->line_number, buffer);
}

void close_file(FileContext *context) {
    fclose(context->file);
}

int main() {
    FileContext context;
    char buffer[MAX_LINE_LENGTH];

    open_file(&context, "example.txt");

    while (read_line(&context, buffer) > 0) {
        print_line(&context, buffer);
    }

    close_file(&context);

    return 0;
}