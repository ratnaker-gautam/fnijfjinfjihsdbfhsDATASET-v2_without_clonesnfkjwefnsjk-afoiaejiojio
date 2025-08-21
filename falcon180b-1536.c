//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 80
#define MAX_BOOK_TITLE_LENGTH 50
#define MAX_BOOK_AUTHOR_LENGTH 50
#define MAX_BOOK_TEXT_LENGTH 1000000
#define MAX_NUM_BOOKS 100

typedef struct {
    char title[MAX_BOOK_TITLE_LENGTH];
    char author[MAX_BOOK_AUTHOR_LENGTH];
    char text[MAX_BOOK_TEXT_LENGTH];
    int num_chapters;
    int current_chapter;
} Book;

int main(void) {
    char filename[MAX_LINE_LENGTH];
    char line[MAX_LINE_LENGTH];
    char search_term[MAX_LINE_LENGTH];
    int found_book = 0;
    int num_books = 0;
    Book library[MAX_NUM_BOOKS];

    // Initialize library
    for (int i = 0; i < MAX_NUM_BOOKS; i++) {
        library[i].num_chapters = 0;
        library[i].current_chapter = 0;
    }

    // Load library
    printf("Enter filename containing library data: ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file!\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (line[0] == 'B') {
            strcpy(library[num_books].title, &line[2]);
            strcpy(library[num_books].author, &line[strlen(library[num_books].title) + 3]);
            library[num_books].num_chapters = 0;
            library[num_books].current_chapter = 0;
            num_books++;
        } else if (line[0] == 'C') {
            int chapter_num = atoi(&line[2]);
            library[found_book].num_chapters++;
            library[found_book].current_chapter = chapter_num;
        } else if (line[0] == 'T') {
            strcpy(&library[found_book].text[library[found_book].current_chapter * MAX_LINE_LENGTH], &line[2]);
        }
    }

    fclose(fp);

    // Search for book
    printf("Enter book title to search for: ");
    scanf("%s", search_term);

    for (int i = 0; i < num_books; i++) {
        if (strcmp(library[i].title, search_term) == 0) {
            found_book = i;
            break;
        }
    }

    if (found_book == 0) {
        printf("Book not found!\n");
        exit(1);
    }

    // Read book
    printf("Reading book...\n");
    for (int i = 0; i < library[found_book].num_chapters; i++) {
        printf("\nChapter %d:\n", i + 1);
        printf("%s", &library[found_book].text[i * MAX_LINE_LENGTH]);
    }

    return 0;
}