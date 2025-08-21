//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_SIZE 1000000
#define MAX_LINE_SIZE 1000

typedef struct {
    char title[MAX_LINE_SIZE];
    char author[MAX_LINE_SIZE];
    char content[MAX_BOOK_SIZE];
    int content_size;
} Ebook;

void load_ebook(Ebook *ebook, FILE *file) {
    char line[MAX_LINE_SIZE];
    int content_size = 0;

    fseek(file, 0, SEEK_SET);
    fgets(line, MAX_LINE_SIZE, file);
    sscanf(line, "Title: %s\n", ebook->title);

    fgets(line, MAX_LINE_SIZE, file);
    sscanf(line, "Author: %s\n", ebook->author);

    while (fgets(line, MAX_LINE_SIZE, file)) {
        content_size += strlen(line);
        if (content_size > MAX_BOOK_SIZE) {
            break;
        }
        strcat(ebook->content, line);
    }

    ebook->content_size = content_size;
}

void display_ebook(Ebook *ebook) {
    printf("Title: %s\n", ebook->title);
    printf("Author: %s\n", ebook->author);
    printf("Content size: %d\n", ebook->content_size);
    printf("Content:\n%s", ebook->content);
}

int main(int argc, char *argv[]) {
    Ebook ebook;
    FILE *file;

    if (argc!= 2) {
        printf("Usage: %s <ebook_file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening ebook file.\n");
        return 1;
    }

    load_ebook(&ebook, file);
    fclose(file);

    display_ebook(&ebook);

    return 0;
}