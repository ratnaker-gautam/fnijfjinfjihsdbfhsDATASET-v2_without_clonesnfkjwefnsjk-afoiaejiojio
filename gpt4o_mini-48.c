//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 5
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Ebook;

void loadBook(Ebook *book, const char *title, const char *content) {
    strncpy(book->title, title, MAX_TITLE_LENGTH);
    strncpy(book->content, content, MAX_CONTENT_LENGTH);
}

void displayEbook(Ebook *book, int *position) {
    printf("\n===============================\n");
    printf("Currently Reading: %s\n", book->title);
    printf("===============================\n");
    
    char *content = book->content;
    int length = strlen(content);
    
    int left_to_display = length - *position;
    int to_display = left_to_display < 50 ? left_to_display : 50;

    for (int i = 0; i < to_display; i++) {
        putchar(content[*position + i]);
    }
    putchar('\n');

    *position += to_display;
    if (*position >= length) {
        *position = length; // Ensure not to exceed
    }
}

void displayMenu() {
    printf("\nEbook Reader Menu:\n");
    printf("1. Next Page\n");
    printf("2. Previous Page\n");
    printf("3. Go to Beginning\n");
    printf("4. Quit\n");
}

int main() {
    Ebook books[MAX_BOOKS];
    loadBook(&books[0], "Adventure in C", "Once upon a time in a land of code... (50 pages worth of text here...)");
    loadBook(&books[1], "The C Chronicles", "In a realm where compilers rule... (50 pages worth of text here...)");
    loadBook(&books[2], "Journey through Functions", "Functions were crafted for a reason... (50 pages worth of text here...)");

    int choice, bookIndex = 0, position = 0;

    while (1) {
        printf("\n==================================================\n");
        displayEbook(&books[bookIndex], &position);
        
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Next Page
                if (position < strlen(books[bookIndex].content)) {
                    printf("\nTurning to the next page...\n");
                } else {
                    printf("\nYou have reached the end of the book!\n");
                }
                break;
                
            case 2: // Previous Page
                if (position > 50) {
                    position -= 50;
                    printf("\nGoing back a page...\n");
                } else if (position > 0) {
                    position = 0;
                    printf("\nYou are now at the beginning of the book.\n");
                } else {
                    printf("\nYou are already at the beginning!\n");
                }
                break;

            case 3: // Go to Beginning
                position = 0;
                printf("\nYou are back at the start of the book!\n");
                break;

            case 4: // Quit
                printf("Exiting the ebook reader. Happy reading!\n");
                exit(0);

            default:
                printf("Invalid choice! Please enter a number between 1 and 4.\n");
        }
    }

    return 0;
}