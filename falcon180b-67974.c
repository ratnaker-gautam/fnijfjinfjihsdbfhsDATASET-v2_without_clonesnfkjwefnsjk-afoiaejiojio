//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BOOKS 100
#define MAX_PAGES 1000
#define MAX_WORDS 10000

typedef struct {
    char title[50];
    char author[50];
    int pages;
    int words;
} Book;

void addBook(Book* library, int numBooks, char* title, char* author, int pages, int words) {
    if (numBooks >= MAX_BOOKS) {
        printf("Error: Library is full.\n");
        return;
    }
    strcpy(library[numBooks].title, title);
    strcpy(library[numBooks].author, author);
    library[numBooks].pages = pages;
    library[numBooks].words = words;
    numBooks++;
}

void displayBook(Book book) {
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Pages: %d\n", book.pages);
    printf("Words: %d\n", book.words);
}

void sortByPages(Book* library, int numBooks) {
    for (int i = 0; i < numBooks - 1; i++) {
        for (int j = i + 1; j < numBooks; j++) {
            if (library[i].pages > library[j].pages) {
                Book temp = library[i];
                library[i] = library[j];
                library[j] = temp;
            }
        }
    }
}

void sortByWords(Book* library, int numBooks) {
    for (int i = 0; i < numBooks - 1; i++) {
        for (int j = i + 1; j < numBooks; j++) {
            if (library[i].words > library[j].words) {
                Book temp = library[i];
                library[i] = library[j];
                library[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Book library[MAX_BOOKS];
    int numBooks = 0;

    addBook(library, numBooks, "Harry Potter and the Philosopher's Stone", "J.K. Rowling", 223, 76689);
    addBook(library, numBooks, "The Hobbit", "J.R.R. Tolkien", 305, 95844);
    addBook(library, numBooks, "The Lord of the Rings", "J.R.R. Tolkien", 1178, 473631);
    addBook(library, numBooks, "The Hunger Games", "Suzanne Collins", 374, 100189);
    addBook(library, numBooks, "The Great Gatsby", "F. Scott Fitzgerald", 180, 47306);

    printf("Library:\n");
    for (int i = 0; i < numBooks; i++) {
        displayBook(library[i]);
    }

    printf("\nSorted by pages:\n");
    sortByPages(library, numBooks);
    for (int i = 0; i < numBooks; i++) {
        displayBook(library[i]);
    }

    printf("\nSorted by words:\n");
    sortByWords(library, numBooks);
    for (int i = 0; i < numBooks; i++) {
        displayBook(library[i]);
    }

    return 0;
}