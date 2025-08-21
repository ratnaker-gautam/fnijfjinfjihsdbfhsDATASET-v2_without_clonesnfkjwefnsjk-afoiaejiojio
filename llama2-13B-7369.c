//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define EBOOK_MAX_PAGES 100
#define EBOOK_MAX_WORDS_PER_PAGE 50

typedef struct {
    char *title;
    char *author;
    char *content[EBOOK_MAX_PAGES];
} ebook_t;

void load_ebook(ebook_t *eb) {
    FILE *file = fopen("example_ebook.txt", "r");
    char line[100];
    int page = 0;

    if (file == NULL) {
        printf("Error: unable to open ebook file\n");
        return;
    }

    while (fgets(line, 100, file) != NULL) {
        if (page == EBOOK_MAX_PAGES) {
            break;
        }

        if (sscanf(line, "%d%n", &eb->content[page][0], &eb->content[page][1]) == 2) {
            eb->content[page][1] = '\0';
            page++;
        }
    }

    fclose(file);
}

void display_ebook(ebook_t *eb) {
    int page = 0;

    printf("Title: %s\nAuthor: %s\n\n", eb->title, eb->author);

    while (page < EBOOK_MAX_PAGES) {
        printf("%d. %s\n", page + 1, eb->content[page]);
        page++;
    }

    printf("\n");
}

int main() {
    ebook_t eb;

    load_ebook(&eb);
    display_ebook(&eb);

    return 0;
}