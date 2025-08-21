//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 1000

typedef struct {
    char *line;
    int line_num;
} Line;

typedef struct {
    Line *lines;
    int num_lines;
} Ebook;

Ebook *ebook_create(void) {
    Ebook *ebook = (Ebook *)malloc(sizeof(Ebook));
    if (ebook == NULL) {
        printf("Error: Out of memory.\n");
        return NULL;
    }

    ebook->lines = (Line *)malloc(MAX_NUM_LINES * sizeof(Line));
    if (ebook->lines == NULL) {
        printf("Error: Out of memory.\n");
        free(ebook);
        return NULL;
    }

    ebook->num_lines = 0;

    return ebook;
}

void ebook_destroy(Ebook *ebook) {
    for (int i = 0; i < ebook->num_lines; i++) {
        free(ebook->lines[i].line);
    }

    free(ebook->lines);
    free(ebook);
}

void ebook_add_line(Ebook *ebook, const char *line, int line_num) {
    if (ebook->num_lines >= MAX_NUM_LINES) {
        printf("Error: Too many lines.\n");
        return;
    }

    Line *new_line = (Line *)malloc(sizeof(Line));
    if (new_line == NULL) {
        printf("Error: Out of memory.\n");
        return;
    }

    new_line->line = strdup(line);
    new_line->line_num = line_num;

    ebook->lines[ebook->num_lines++] = *new_line;
}

int main(int argc, char *argv[]) {
    Ebook *ebook = ebook_create();
    if (ebook == NULL) {
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int line_num = 1;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        ebook_add_line(ebook, line, line_num++);
    }

    for (int i = 0; i < ebook->num_lines; i++) {
        printf("%d: %s\n", ebook->lines[i].line_num, ebook->lines[i].line);
    }

    ebook_destroy(ebook);

    return 0;
}