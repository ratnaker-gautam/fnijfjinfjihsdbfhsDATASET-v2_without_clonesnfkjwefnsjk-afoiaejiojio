//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_BOOKS 10

typedef struct {
    char title[100];
    char filename[100];
} Book;

Book library[MAX_BOOKS];
int book_count = 0;

void loadBooks() {
    // Hardcoding some books for demonstration. In a real scenario, this could be loaded from a file or database.
    strcpy(library[0].title, "Pride and Prejudice");
    strcpy(library[0].filename, "pride_prejudice.txt");
    
    strcpy(library[1].title, "Moby Dick");
    strcpy(library[1].filename, "moby_dick.txt");
    
    book_count = 2;  // Number of books in the library
}

void displayBooks() {
    printf("Available Books: \n");
    for (int i = 0; i < book_count; i++) {
        printf("%d. %s\n", i + 1, library[i].title);
    }
    printf("Choose a book (1-%d) or 0 to exit: ", book_count);
}

void readBook(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int line_count = 0;

    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
        line_count++;
        if (line_count % 20 == 0) { // Pause every 20 lines
            printf("\nPress Enter to continue or 'q' to quit: ");
            char user_input = getchar();
            if (user_input == 'q') {
                break;
            }
            while (getchar() != '\n'); // Clear the newline character from the buffer
        }
    }

    fclose(file);
}

int main() {
    loadBooks();
    int choice;

    while (1) {
        displayBooks();
        scanf("%d", &choice);
        while (getchar() != '\n'); // Clear the newline character from the buffer

        if (choice == 0) {
            printf("Exiting the ebook reader... Bye!\n");
            break;
        } else if (choice < 1 || choice > book_count) {
            printf("Invalid choice. Please try again.\n");
        } else {
            readBook(library[choice - 1].filename);
        }
    }

    return 0;
}