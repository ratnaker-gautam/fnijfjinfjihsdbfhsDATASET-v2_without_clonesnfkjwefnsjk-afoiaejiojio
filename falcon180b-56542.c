//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000 // Maximum length of a line
#define MAX_FILE_SIZE 1000000 // Maximum size of a file

typedef struct {
    char *filename; // Filename of the ebook
    FILE *file; // File pointer for the ebook
    int num_lines; // Number of lines in the ebook
    char *lines[MAX_LINE_LENGTH]; // Array of lines in the ebook
} Ebook;

void init_ebook(Ebook *ebook) {
    ebook->filename = NULL;
    ebook->file = NULL;
    ebook->num_lines = 0;
}

void free_ebook(Ebook *ebook) {
    if (ebook->filename!= NULL) {
        free(ebook->filename);
    }
    if (ebook->file!= NULL) {
        fclose(ebook->file);
    }
    for (int i = 0; i < ebook->num_lines; i++) {
        if (ebook->lines[i]!= NULL) {
            free(ebook->lines[i]);
        }
    }
}

bool load_ebook(Ebook *ebook, const char *filename) {
    ebook->filename = strdup(filename);
    ebook->file = fopen(filename, "r");
    if (ebook->file == NULL) {
        fprintf(stderr, "Error: could not open ebook file %s\n", filename);
        free_ebook(ebook);
        return false;
    }
    int num_lines = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, ebook->file)!= NULL) {
        ebook->lines[num_lines] = strdup(line);
        num_lines++;
        if (num_lines >= MAX_LINE_LENGTH) {
            fprintf(stderr, "Error: ebook file %s is too large\n", filename);
            free_ebook(ebook);
            return false;
        }
    }
    ebook->num_lines = num_lines;
    return true;
}

void print_ebook(Ebook *ebook) {
    printf("Ebook filename: %s\n", ebook->filename);
    printf("Number of lines: %d\n", ebook->num_lines);
    for (int i = 0; i < ebook->num_lines; i++) {
        printf("%s\n", ebook->lines[i]);
    }
}

int main() {
    Ebook ebook;
    init_ebook(&ebook);
    if (load_ebook(&ebook, "example.txt")) {
        print_ebook(&ebook);
        free_ebook(&ebook);
    }
    return 0;
}