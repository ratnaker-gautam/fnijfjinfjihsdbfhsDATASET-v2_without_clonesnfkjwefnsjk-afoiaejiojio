//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define EBOOK_MAX_PAGES 100
#define EBOOK_MAX_WORDS 1000

typedef struct {
    char *title;
    char *author;
    char *text;
} ebook_t;

ebook_t ebooks[EBOOK_MAX_PAGES];
int current_ebook = 0;

void init_ebooks(void) {
    ebooks[0].title = "The Great Gatsby";
    ebooks[0].author = "F. Scott Fitzgerald";
    ebooks[0].text = "In the town of West Egg, Long Island, there lived a man named Gatsby...";

    ebooks[1].title = "To Kill a Mockingbird";
    ebooks[1].author = "Harper Lee";
    ebooks[1].text = "In the Deep South, a young girl named Scout Finch...";

    current_ebook = 0;
}

void turn_page(void) {
    if (current_ebook < EBOOK_MAX_PAGES - 1) {
        current_ebook++;
        printf("Turning page %d of %d...\n", current_ebook, EBOOK_MAX_PAGES);
    }
}

void display_ebook(void) {
    printf("Current ebook: %s, by %s\n", ebooks[current_ebook].title, ebooks[current_ebook].author);
    printf("%s\n", ebooks[current_ebook].text);
}

int main(void) {
    srand(time(NULL));

    init_ebooks();

    while (1) {
        display_ebook();
        turn_page();

        // Here's the creative twist: sometimes, a random word will be highlighted!
        int random_word_index = rand() % EBOOK_MAX_WORDS;
        printf("Highlighted word: %s\n", ebooks[current_ebook].text + random_word_index);
    }

    return 0;
}