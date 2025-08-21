//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char *data;
    int length;
} String;

typedef struct {
    String **lines;
    int num_lines;
} Ebook;

Ebook *ebook_create() {
    Ebook *ebook = malloc(sizeof(Ebook));
    ebook->lines = NULL;
    ebook->num_lines = 0;
    return ebook;
}

void ebook_destroy(Ebook *ebook) {
    int i;
    for (i = 0; i < ebook->num_lines; i++) {
        free(ebook->lines[i]);
    }
    free(ebook->lines);
    free(ebook);
}

void ebook_load(Ebook *ebook, FILE *file) {
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        ebook_append_line(ebook, line);
    }
}

void ebook_append_line(Ebook *ebook, char *line) {
    String *string = malloc(sizeof(String));
    string->data = malloc(strlen(line) + 1);
    strcpy(string->data, line);
    string->length = strlen(line);
    ebook->lines = realloc(ebook->lines, sizeof(String *) * (ebook->num_lines + 1));
    ebook->lines[ebook->num_lines] = string;
    ebook->num_lines++;
}

void ebook_print(Ebook *ebook) {
    int i;
    for (i = 0; i < ebook->num_lines; i++) {
        printf("%s\n", ebook->lines[i]->data);
    }
}

int main() {
    Ebook *ebook = ebook_create();
    FILE *file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    ebook_load(ebook, file);
    ebook_print(ebook);
    ebook_destroy(ebook);
    fclose(file);
    return 0;
}