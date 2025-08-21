//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_CHARS 5000

typedef struct {
    char title[MAX_CHARS];
    char author[MAX_CHARS];
    char content[MAX_CHARS][MAX_LINES][MAX_CHARS];
    int lines;
} eBook;

void load_ebook(eBook *ebook, const char *filename) {
    FILE *file = fopen(filename, "r");
    char line[MAX_CHARS][MAX_CHARS];
    char title[MAX_CHARS], author[MAX_CHARS];
    int line_num = 0;

    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    fscanf(file, "%s %s", title, author);

    strcpy(ebook->title, title);
    strcpy(ebook->author, author);

    while (fgets(line, sizeof(line), file) != NULL) {
        if (line_num >= MAX_LINES * MAX_CHARS) {
            fprintf(stderr, "Error: eBook too large\n");
            exit(EXIT_FAILURE);
        }

        strcpy(ebook->content[ebook->lines][line_num], line);
        ebook->lines++;
        line_num++;
    }

    fclose(file);
}

void print_ebook(const eBook *ebook) {
    printf("\nTitle: %s\nAuthor: %s\n\n", ebook->title, ebook->author);

    for (int i = 0; i < ebook->lines; i++) {
        printf("%s", ebook->content[i]);
    }
}

int main(int argc, char *argv[]) {
    eBook ebook;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ebook.txt>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    load_ebook(&ebook, argv[1]);
    print_ebook(&ebook);

    return EXIT_SUCCESS;
}