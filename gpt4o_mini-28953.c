//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 256

typedef struct {
    char title[50];
    char author[50];
    char content[MAX_LINES][MAX_LINE_LENGTH];
    int total_lines;
} EBook;

void clear_console() {
    printf("\033[H\033[J"); // ANSI escape code to clear the console
}

void display_book(EBook *book) {
    clear_console();
    printf("Title: %s\n", book->title);
    printf("Author: %s\n\n", book->author);
    
    for(int i = 0; i < book->total_lines; i++) {
        printf("%s", book->content[i]);
    }
}

void read_book(EBook *book, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    fscanf(file, "%[^\n]\n", book->title);
    fscanf(file, "%[^\n]\n", book->author);

    book->total_lines = 0;
    while (fgets(book->content[book->total_lines], MAX_LINE_LENGTH, file) && 
           book->total_lines < MAX_LINES) {
        book->total_lines++;
    }
    
    fclose(file);
}

void search_term(EBook *book) {
    char term[50];
    printf("Enter search term: ");
    scanf("%s", term);
    
    clear_console();
    printf("Search Results for: %s\n\n", term);
    for (int i = 0; i < book->total_lines; i++) {
        if (strstr(book->content[i], term)) {
            printf("%s", book->content[i]);
        }
    }
    
    printf("\nPress Enter to continue...");
    getchar(); // to consume the newline character from previous input
    getchar(); // to wait for 'Enter' key
}

void navigate_book(EBook *book) {
    int choice;
    do {
        clear_console();
        printf("1. View Book\n");
        printf("2. Search Term\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                display_book(book);
                printf("\nPress Enter to go back...");
                getchar(); // To consume the newline
                getchar(); // To wait for 'Enter' key
                break;
            case 2:
                search_term(book);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 3);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <ebook_file>\n", argv[0]);
        return 1;
    }

    EBook myBook;
    read_book(&myBook, argv[1]);
    navigate_book(&myBook);

    return 0;
}