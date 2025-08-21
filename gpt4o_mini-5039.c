//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_PAGES 100
#define PAGE_SIZE 10

typedef struct {
    char lines[PAGE_SIZE][MAX_LINE_LENGTH];
    int lineCount;
} Page;

typedef struct {
    Page pages[MAX_PAGES];
    int pageCount;
} Book;

void loadBook(const char *filename, Book *book);
void displayPage(Book *book, int pageNumber);
void clearScreen();
void showHelp();

int main() {
    Book myBook;
    myBook.pageCount = 0;
    int currentPage = 0;

    char filename[100];
    printf("Curious Reader: What book do you wish to read? Enter the filename: ");
    scanf("%s", filename);

    loadBook(filename, &myBook);

    if (myBook.pageCount == 0) {
        printf("Alas! No content found in this book.\n");
        return 1;
    }

    char command[20];

    while (1) {
        clearScreen();
        displayPage(&myBook, currentPage);

        printf("\nWhat would you like to do?\n");
        printf("Enter 'next' to read the next page,\n");
        printf("'prev' to go back a page,\n");
        printf("'jump' to navigate to a specific page,\n");
        printf("'help' for help,\n");
        printf("or 'exit' to leave the book.\n> ");
        
        scanf("%s", command);

        if (strcmp(command, "next") == 0) {
            if (currentPage < myBook.pageCount - 1)
                currentPage++;
            else
                printf("You are already on the last page! How curious.\n");
        } else if (strcmp(command, "prev") == 0) {
            if (currentPage > 0)
                currentPage--;
            else
                printf("You are already on the first page! How curious.\n");
        } else if (strcmp(command, "jump") == 0) {
            int pageNumber;
            printf("Curious Reader: Which page do you wish to jump to? ");
            scanf("%d", &pageNumber);
            if (pageNumber >= 1 && pageNumber <= myBook.pageCount) {
                currentPage = pageNumber - 1;
            } else {
                printf("Oh dear! That's not a valid page number.\n");
            }
        } else if (strcmp(command, "help") == 0) {
            showHelp();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Hmm, I didn't understand that. Perhaps try 'help'?\n");
        }

        getchar(); // Consume the newline character
        printf("Press Enter to continue...");
        getchar();
    }

    printf("Thank you for reading! Until next time.\n");
    return 0;
}

void loadBook(const char *filename, Book *book) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Ah! The book cannot be found. Make sure the filename is correct.\n");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int currentPage = 0;
    
    while (fgets(line, sizeof(line), file) && currentPage < MAX_PAGES) {
        if (book->pages[currentPage].lineCount < PAGE_SIZE) {
            strcpy(book->pages[currentPage].lines[book->pages[currentPage].lineCount], line);
            book->pages[currentPage].lineCount++;
        } else {
            currentPage++;
            if (currentPage < MAX_PAGES) {
                strcpy(book->pages[currentPage].lines[0], line);
                book->pages[currentPage].lineCount = 1;
            } else {
                printf("The book is too long! Only reading the first %d pages.\n", MAX_PAGES);
                break;
            }
        }
    }

    fclose(file);
    book->pageCount = currentPage + 1;
}

void displayPage(Book *book, int pageNumber) {
    if (pageNumber < 0 || pageNumber >= book->pageCount) {
        printf("This page does not exist. What a mystery!\n");
        return;
    }

    printf("Page %d of %d:\n", pageNumber + 1, book->pageCount);
    for (int i = 0; i < book->pages[pageNumber].lineCount; i++) {
        printf("%s", book->pages[pageNumber].lines[i]);
    }
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear terminal
}

void showHelp() {
    printf("Help Menu:\n");
    printf("- 'next': Go to the next page.\n");
    printf("- 'prev': Go back to the previous page.\n");
    printf("- 'jump': Jump to a specified page number.\n");
    printf("- 'help': Display this help menu.\n");
    printf("- 'exit': Leave the ebook reader.\n");
}