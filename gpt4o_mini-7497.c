//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_CHAPTERS 100
#define BUFFER_SIZE 256

typedef struct {
    char title[BUFFER_SIZE];
    char chapters[MAX_CHAPTERS][BUFFER_SIZE];
    int chapter_count;
} Book;

Book library[MAX_BOOKS];
int book_count = 0;

void loadBook(const char *filename);
void displayChapters(Book *book);
void readChapter(Book *book, int chapter_index);
void displayMenu();

int main() {
    char filename[BUFFER_SIZE];
    printf("Welcome, traveler! What is the title of the enchanted tome? (Enter filename): ");
    scanf("%s", filename);
    
    loadBook(filename);
    
    while (1) {
        displayMenu();
        int choice;
        printf("Choose your path (1 to %d): ", book_count);
        scanf("%d", &choice);
        if (choice < 1 || choice > book_count) {
            printf("Your choice is not valid, adventurer. Please try again.\n");
            continue;
        }
        
        displayChapters(&library[choice - 1]);
        int chapter_choice;
        printf("Which chapter shall you read? (1 to %d): ", library[choice - 1].chapter_count);
        scanf("%d", &chapter_choice);
        
        if (chapter_choice < 1 || chapter_choice > library[choice - 1].chapter_count) {
            printf("An elusive chapter, indeed! Please try again.\n");
            continue;
        }

        readChapter(&library[choice - 1], chapter_choice - 1);
    }

    return 0;
}

void loadBook(const char *filename) {
    if (book_count >= MAX_BOOKS) {
        printf("The library is full, no more tomes can be added.\n");
        return;
    }
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("The tome could not be found in these realms.\n");
        exit(1);
    }

    Book *book = &library[book_count++];
    fgets(book->title, BUFFER_SIZE, file);
    book->title[strcspn(book->title, "\n")] = '\0';  // Remove newline character
    
    book->chapter_count = 0;
    while (fgets(book->chapters[book->chapter_count], BUFFER_SIZE, file) && book->chapter_count < MAX_CHAPTERS) {
        book->chapters[book->chapter_count][strcspn(book->chapters[book->chapter_count], "\n")] = '\0';  // Remove newline character
        book->chapter_count++;
    }
    fclose(file);
    printf("The tome '%s' has been added to the library!\n", book->title);
}

void displayChapters(Book *book) {
    printf("\nChapters of '%s':\n", book->title);
    for (int i = 0; i < book->chapter_count; i++) {
        printf("  Chapter %d: %s\n", i + 1, book->chapters[i]);
    }
}

void readChapter(Book *book, int chapter_index) {
    printf("\nReading '%s' - Chapter %d:\n", book->title, chapter_index + 1);
    printf("... (content of the chapter is not actually loaded for this puzzle-like journey)\n");
    printf("You imagine the words unfolding in front of you...\n");
}

void displayMenu() {
    printf("\nA crossroads of choices unfolds before you:\n");
    for (int i = 0; i < book_count; i++) {
        printf("  %d) '%s'\n", i + 1, library[i].title);
    }
}