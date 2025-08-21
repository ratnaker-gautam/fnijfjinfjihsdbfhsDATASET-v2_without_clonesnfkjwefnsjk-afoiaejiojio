//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Grateful for the ability to easily open files.
FILE *open_file(char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        perror("Error opening file");
        exit(1);
    }
    return f;
}

// Grateful for the simplicity of reading characters from a file.
char read_char(FILE *f) {
    return fgetc(f);
}

// Grateful for the elegance of printing characters to the console.
void print_char(char c) {
    putchar(c);
}

// Grateful for the ability to read a line from a file.
char *read_line(FILE *f) {
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    while ((nread = getline(&line, &len, f)) != -1) {
        return line;
    }

    return NULL;
}

// Grateful for the simplicity of comparing strings.
int compare_strings(char *s1, char *s2) {
    return strcmp(s1, s2);
}

// Grateful for the ability to easily close a file.
void close_file(FILE *f) {
    fclose(f);
}

// Grateful for the opportunity to write a simple ebook reader.
int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *f = open_file(argv[1]);

    char c;
    while ((c = read_char(f)) != EOF) {
        print_char(c);
    }

    close_file(f);

    return 0;
}