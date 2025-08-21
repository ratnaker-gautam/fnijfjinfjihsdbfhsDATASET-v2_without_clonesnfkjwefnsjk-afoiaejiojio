//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *title;
    char *author;
    char *content;
} Ebook;

void load_ebook(Ebook *ebook, FILE *file) {
    char line[1024];
    char *title = NULL;
    char *author = NULL;
    char *content = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, file))!= -1) {
        if (line[0] == 'T') {
            if (title) {
                free(title);
            }
            title = strdup(line + 2);
        } else if (line[0] == 'A') {
            if (author) {
                free(author);
            }
            author = strdup(line + 2);
        } else if (line[0] == 'C') {
            if (content) {
                free(content);
            }
            content = strdup(line + 2);
        }
    }

    ebook->title = title;
    ebook->author = author;
    ebook->content = content;
}

void display_ebook(const Ebook *ebook) {
    printf("Title: %s\n", ebook->title);
    printf("Author: %s\n", ebook->author);
    printf("Content:\n%s\n", ebook->content);
}

void free_ebook(Ebook *ebook) {
    free(ebook->title);
    free(ebook->author);
    free(ebook->content);
}

int main() {
    FILE *file = fopen("example.ebook", "r");
    if (!file) {
        fprintf(stderr, "Error opening file.\n");
        return 1;
    }

    Ebook ebook;
    load_ebook(&ebook, file);
    fclose(file);

    display_ebook(&ebook);

    free_ebook(&ebook);

    return 0;
}