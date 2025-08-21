//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *text;
    int length;
} Line;

typedef struct {
    Line *lines;
    int num_lines;
} File;

void read_file(const char *filename, File *file) {
    FILE *fp;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        exit(1);
    }

    file->lines = NULL;
    file->num_lines = 0;

    while ((read = getline(&line, &len, fp))!= -1) {
        if (read > 0 && line[read - 1] == '\n') {
            line[--read] = '\0';
        }
        add_line(file, line);
    }

    free(line);
    fclose(fp);
}

void add_line(File *file, const char *text) {
    Line *line = malloc(sizeof(Line));
    line->text = strdup(text);
    line->length = strlen(text);

    file->lines = realloc(file->lines, sizeof(Line) * (file->num_lines + 1));
    file->lines[file->num_lines] = *line;
    file->num_lines++;
}

void print_file(const File *file) {
    for (int i = 0; i < file->num_lines; i++) {
        printf("%s\n", file->lines[i].text);
    }
}

void free_file(File *file) {
    for (int i = 0; i < file->num_lines; i++) {
        free(file->lines[i].text);
    }
    free(file->lines);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    char *input_filename = argv[1];
    char *output_filename = argv[2];

    File input_file, output_file;

    read_file(input_filename, &input_file);

    FILE *fp;
    fp = fopen(output_filename, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file '%s' for writing\n", output_filename);
        exit(1);
    }

    for (int i = 0; i < input_file.num_lines; i++) {
        Line *line = &input_file.lines[i];
        fprintf(fp, "  %*s ", 4 * (int)ceil(line->length / 4.0), line->text);
        if (i % 2 == 1) {
            fprintf(fp, "\n");
        }
    }

    fclose(fp);

    free_file(&input_file);
    free_file(&output_file);

    return 0;
}