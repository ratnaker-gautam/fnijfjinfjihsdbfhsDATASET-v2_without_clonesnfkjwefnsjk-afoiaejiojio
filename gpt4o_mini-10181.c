//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 50
#define LOG_FILE "activity_log.txt"

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
    int available; // 1 for available, 0 for checked out
} Book;

Book library[MAX_BOOKS];
int book_count = 0;

void init_library();
void display_books();
void check_out_book();
void check_in_book();
void log_activity(const char *activity);

int main() {
    int choice;
    init_library();

    while(1) {
        printf("\n=== Futuristic Library Management System ===\n");
        printf("1. Display Available Books\n");
        printf("2. Check Out a Book\n");
        printf("3. Check In a Book\n");
        printf("4. Exit\n");
        printf("Please enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                display_books();
                break;
            case 2:
                check_out_book();
                break;
            case 3:
                check_in_book();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}

void init_library() {
    // Sample books initialization
    strcpy(library[0].title, "Dune");
    strcpy(library[0].author, "Frank Herbert");
    library[0].available = 1;

    strcpy(library[1].title, "Neuromancer");
    strcpy(library[1].author, "William Gibson");
    library[1].available = 1;

    strcpy(library[2].title, "The Moon is a Harsh Mistress");
    strcpy(library[2].author, "Robert A. Heinlein");
    library[2].available = 1;

    book_count = 3;
}

void display_books() {
    printf("\nAvailable Books:\n");
    for(int i = 0; i < book_count; i++) {
        if (library[i].available) {
            printf("Title: %s, Author: %s\n", library[i].title, library[i].author);
        }
    }
}

void check_out_book() {
    char title[TITLE_LENGTH];
    printf("Enter the title of the book to check out: ");
    getchar();  // Clear the newline character from the input buffer
    fgets(title, TITLE_LENGTH, stdin);
    title[strcspn(title, "\n")] = 0;  // Remove the newline character

    for(int i = 0; i < book_count; i++) {
        if (strcmp(library[i].title, title) == 0 && library[i].available) {
            library[i].available = 0; // Mark as checked out
            printf("You have checked out: %s\n", library[i].title);
            log_activity("Checked out book: ");
            log_activity(library[i].title);
            return;
        }
    }
    printf("Book not found or unavailable.\n");
}

void check_in_book() {
    char title[TITLE_LENGTH];
    printf("Enter the title of the book to check in: ");
    getchar();  // Clear the newline character from the input buffer
    fgets(title, TITLE_LENGTH, stdin);
    title[strcspn(title, "\n")] = 0;  // Remove the newline character

    for(int i = 0; i < book_count; i++) {
        if (strcmp(library[i].title, title) == 0 && !library[i].available) {
            library[i].available = 1; // Mark as available
            printf("You have checked in: %s\n", library[i].title);
            log_activity("Checked in book: ");
            log_activity(library[i].title);
            return;
        }
    }
    printf("Book not found or already available.\n");
}

void log_activity(const char *activity) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        printf("Error opening log file!\n");
        return;
    }
    fprintf(file, "%s%s\n", activity, (activity + strlen(activity))); // Log the activity
    fclose(file);
}