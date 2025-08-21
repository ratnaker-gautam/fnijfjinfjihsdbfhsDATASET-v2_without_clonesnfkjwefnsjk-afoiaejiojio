//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int book_count;
} EbookReader;

void init_ebook_reader(EbookReader *reader) {
    reader->book_count = 0;
}

void add_book(EbookReader *reader, const char *title, const char *content) {
    if (reader->book_count >= MAX_BOOKS) {
        printf("Book limit reached!\n");
        return;
    }
    
    strncpy(reader->books[reader->book_count].title, title, MAX_TITLE_LENGTH);
    strncpy(reader->books[reader->book_count].content, content, MAX_CONTENT_LENGTH);
    reader->book_count++;
    printf("Added book: %s\n", title);
}

void list_books(EbookReader *reader) {
    if (reader->book_count == 0) {
        printf("No books available.\n");
        return;
    }

    printf("Available Books:\n");
    for (int i = 0; i < reader->book_count; i++) {
        printf("%d: %s\n", i + 1, reader->books[i].title);
    }
}

void read_book(EbookReader *reader, int index) {
    if (index < 0 || index >= reader->book_count) {
        printf("Invalid book selection.\n");
        return;
    }

    printf("Reading %s:\n", reader->books[index].title);
    printf("%s\n", reader->books[index].content);
}

void remove_book(EbookReader *reader, int index) {
    if (index < 0 || index >= reader->book_count) {
        printf("Invalid book selection.\n");
        return;
    }

    for (int i = index; i < reader->book_count - 1; i++) {
        reader->books[i] = reader->books[i + 1];
    }
    reader->book_count--;
    printf("Removed book: %s\n", reader->books[index].title);
}

void save_books(EbookReader *reader, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error saving books to file!\n");
        return;
    }

    for (int i = 0; i < reader->book_count; i++) {
        fprintf(file, "%s\n%s\n", reader->books[i].title, reader->books[i].content);
    }
    fclose(file);
    printf("Books saved to %s\n", filename);
}

void load_books(EbookReader *reader, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error loading books from file!\n");
        return;
    }

    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];

    while (fgets(title, sizeof(title), file)) {
        title[strcspn(title, "\n")] = 0; // Remove newline character
        fgets(content, sizeof(content), file);
        content[strcspn(content, "\n")] = 0; // Remove newline character
        add_book(reader, title, content);
    }
    fclose(file);
    printf("Books loaded from %s\n", filename);
}

void display_menu() {
    printf("\nEbook Reader Menu:\n");
    printf("1. Add Book\n");
    printf("2. List Books\n");
    printf("3. Read Book\n");
    printf("4. Remove Book\n");
    printf("5. Save Books\n");
    printf("6. Load Books\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    EbookReader reader;
    init_ebook_reader(&reader);
    int choice;
    
    do {
        display_menu();
        scanf("%d", &choice);
        getchar(); // to consume newline character

        switch (choice) {
            case 1: {
                char title[MAX_TITLE_LENGTH];
                char content[MAX_CONTENT_LENGTH];
                printf("Enter Book Title: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline
                printf("Enter Book Content: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                add_book(&reader, title, content);
                break;
            }
            case 2:
                list_books(&reader);
                break;
            case 3: {
                int book_index;
                list_books(&reader);
                printf("Select book number to read: ");
                scanf("%d", &book_index);
                read_book(&reader, book_index - 1);
                break;
            }
            case 4: {
                int book_index;
                list_books(&reader);
                printf("Select book number to remove: ");
                scanf("%d", &book_index);
                remove_book(&reader, book_index - 1);
                break;
            }
            case 5: {
                char filename[100];
                printf("Enter filename to save: ");
                scanf("%s", filename);
                save_books(&reader, filename);
                break;
            }
            case 6: {
                char filename[100];
                printf("Enter filename to load: ");
                scanf("%s", filename);
                load_books(&reader, filename);
                break;
            }
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}