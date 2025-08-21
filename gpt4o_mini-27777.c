//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book library[MAX_BOOKS];
    int num_books;
} EbookReader;

void initialize_reader(EbookReader *reader) {
    reader->num_books = 0;
}

void add_book(EbookReader *reader, const char *title, const char *author, const char *content) {
    if (reader->num_books < MAX_BOOKS) {
        strcpy(reader->library[reader->num_books].title, title);
        strcpy(reader->library[reader->num_books].author, author);
        strcpy(reader->library[reader->num_books].content, content);
        reader->num_books++;
        printf("Book '%s' added successfully!\n", title);
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void display_books(EbookReader *reader) {
    if (reader->num_books == 0) {
        printf("No books available in the library.\n");
        return;
    }

    printf("Books in the library:\n");
    for (int i = 0; i < reader->num_books; i++) {
        printf("%d. %s by %s\n", i + 1, reader->library[i].title, reader->library[i].author);
    }
}

void read_book(EbookReader *reader, int index) {
    if (index < 0 || index >= reader->num_books) {
        printf("Invalid book selection.\n");
        return;
    }

    printf("Reading '%s' by %s:\n", reader->library[index].title, reader->library[index].author);
    printf("%s\n", reader->library[index].content);
}

void search_book(EbookReader *reader, const char *query) {
    printf("Searching for '%s'...\n", query);
    int found = 0;
    for (int i = 0; i < reader->num_books; i++) {
        if (strstr(reader->library[i].title, query) != NULL || strstr(reader->library[i].author, query) != NULL) {
            printf("Found: %s by %s\n", reader->library[i].title, reader->library[i].author);
            found = 1;
        }
    }
    if (!found) {
        printf("No matches found for '%s'.\n", query);
    }
}

void remove_book(EbookReader *reader, int index) {
    if (index < 0 || index >= reader->num_books) {
        printf("Invalid book selection.\n");
        return;
    }

    for (int i = index; i < reader->num_books - 1; i++) {
        reader->library[i] = reader->library[i + 1];
    }

    reader->num_books--;
    printf("Book removed successfully!\n");
}

void display_menu() {
    printf("\n--- E-Book Reader Menu ---\n");
    printf("1. Add Book\n");
    printf("2. Display Books\n");
    printf("3. Read Book\n");
    printf("4. Search Book\n");
    printf("5. Remove Book\n");
    printf("6. Exit\n");
}

int main() {
    EbookReader reader;
    initialize_reader(&reader);
    int choice;
    char title[MAX_TITLE_LENGTH], author[MAX_AUTHOR_LENGTH], content[MAX_CONTENT_LENGTH];
    char query[MAX_TITLE_LENGTH];

    do {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character after scanf

        switch (choice) {
            case 1:
                printf("Enter book title: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline
                printf("Enter book author: ");
                fgets(author, sizeof(author), stdin);
                author[strcspn(author, "\n")] = 0; // Remove newline
                printf("Enter book content: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                add_book(&reader, title, author, content);
                break;

            case 2:
                display_books(&reader);
                break;

            case 3:
                printf("Enter the index of the book to read (1 - %d): ", reader.num_books);
                int read_index;
                scanf("%d", &read_index);
                read_book(&reader, read_index - 1); // Convert to 0-based index
                break;

            case 4:
                printf("Enter title or author to search: ");
                fgets(query, sizeof(query), stdin);
                query[strcspn(query, "\n")] = 0; // Remove newline
                search_book(&reader, query);
                break;

            case 5:
                printf("Enter the index of the book to remove (1 - %d): ", reader.num_books);
                int remove_index;
                scanf("%d", &remove_index);
                remove_book(&reader, remove_index - 1); // Convert to 0-based index
                break;

            case 6:
                printf("Exiting the E-Book Reader. Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please choose again.\n");
        }
    } while (choice != 6);

    return 0;
}