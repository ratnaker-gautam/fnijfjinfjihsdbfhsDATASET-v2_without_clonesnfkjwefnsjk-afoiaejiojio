//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <strings.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LINES 1000

typedef struct {
    char *line;
    int length;
} line_t;

typedef struct {
    line_t *lines;
    int num_lines;
} ebook_t;

ebook_t *ebook_create(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    ebook_t *ebook = malloc(sizeof(ebook_t));
    if (ebook == NULL) {
        fclose(file);
        return NULL;
    }

    ebook->num_lines = 0;
    ebook->lines = malloc(sizeof(line_t) * MAX_LINES);
    if (ebook->lines == NULL) {
        free(ebook);
        fclose(file);
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        line_t *new_line = malloc(sizeof(line_t));
        if (new_line == NULL) {
            ebook_destroy(ebook);
            fclose(file);
            return NULL;
        }

        new_line->length = strlen(line);
        new_line->line = malloc(new_line->length + 1);
        if (new_line->line == NULL) {
            free(new_line);
            ebook_destroy(ebook);
            fclose(file);
            return NULL;
        }

        strcpy(new_line->line, line);
        ebook->lines[ebook->num_lines++] = *new_line;
    }

    fclose(file);
    return ebook;
}

void ebook_destroy(ebook_t *ebook) {
    for (int i = 0; i < ebook->num_lines; i++) {
        free(ebook->lines[i].line);
    }
    free(ebook->lines);
    free(ebook);
}

void ebook_print_page(ebook_t *ebook, int page_number, int page_size) {
    int start_line = page_number * page_size;
    int end_line = start_line + page_size;
    if (end_line > ebook->num_lines) {
        end_line = ebook->num_lines;
    }

    for (int i = start_line; i < end_line; i++) {
        printf("%s", ebook->lines[i].line);
    }
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <filename> <page_size>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int page_size = atoi(argv[2]);
    if (page_size <= 0) {
        printf("Page size must be greater than 0.\n");
        return EXIT_FAILURE;
    }

    ebook_t *ebook = ebook_create(argv[1]);
    if (ebook == NULL) {
        printf("Could not open file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    int num_pages = ebook->num_lines / page_size + 1;
    for (int i = 0; i < num_pages; i++) {
        ebook_print_page(ebook, i, page_size);
        printf("\n");
    }

    ebook_destroy(ebook);
    return EXIT_SUCCESS;
}