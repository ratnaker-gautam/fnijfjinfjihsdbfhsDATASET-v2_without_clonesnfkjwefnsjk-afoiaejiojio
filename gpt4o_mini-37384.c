//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 50

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char *content; // Pointer to dynamically allocated content
} Book;

typedef struct {
    Book library[MAX_BOOKS];
    int count;
} EBookReader;

void init_book(Book *book, const char *title, const char *author, const char *content) {
    strncpy(book->title, title, MAX_TITLE_LENGTH);
    strncpy(book->author, author, MAX_AUTHOR_LENGTH);
    book->content = strdup(content); // Duplicate the content string
}

void free_book(Book *book) {
    free(book->content);
}

void add_book(EBookReader *reader, const char *title, const char *author, const char *content) {
    if (reader->count < MAX_BOOKS) {
        init_book(&reader->library[reader->count], title, author, content);
        reader->count++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void display_books(const EBookReader *reader) {
    for (int i = 0; i < reader->count; i++) {
        printf("%d. %s by %s\n", i + 1, reader->library[i].title, reader->library[i].author);
    }
}

void read_book(const Book *book) {
    printf("\nReading \"%s\" by %s:\n%s\n", book->title, book->author, book->content);
}

void futuristic_menu() {
    printf("\n==========================\n");
    printf("       E-BOOK READER      \n");
    printf("==========================\n");
    printf("1. Add Book\n");
    printf("2. Display Books\n");
    printf("3. Read Book\n");
    printf("4. Exit\n");
    printf("==========================\n");
}

int main() {
    EBookReader reader;
    reader.count = 0;

    add_book(&reader, "Futurology: The Future of Mankind", "Alpha Centauri", 
        "In the year 3023, humanity has transcended beyond physical limits...");
    add_book(&reader, "The Singularity Is Near", "Kurzweil 3000", 
        "Artificial Intelligence will surpass human intelligence...");
    add_book(&reader, "Quantum Reality", "Dr. Michio Kaku", 
        "A collaborative stride of quantum mechanics leads us to inter-dimensional travel...");

    int choice, book_index;
    
    while (1) {
        futuristic_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char title[MAX_TITLE_LENGTH];
                char author[MAX_AUTHOR_LENGTH];
                char content[512]; // Assuming the content won't exceed 512 characters

                printf("Enter book title: ");
                getchar(); // Clear the newline left by previous input
                fgets(title, MAX_TITLE_LENGTH, stdin);
                strtok(title, "\n"); // Remove the newline character

                printf("Enter book author: ");
                fgets(author, MAX_AUTHOR_LENGTH, stdin);
                strtok(author, "\n");

                printf("Enter book content: ");
                fgets(content, sizeof(content), stdin);
                strtok(content, "\n");

                add_book(&reader, title, author, content);
                printf("Book added successfully!\n");
                break;
            }
            case 2:
                display_books(&reader);
                break;
            case 3:
                printf("Select a book number to read: ");
                scanf("%d", &book_index);
                if (book_index > 0 && book_index <= reader.count) {
                    read_book(&reader.library[book_index - 1]);
                } else {
                    printf("Invalid book number!\n");
                }
                break;
            case 4:
                // Free allocated memory for each book before exiting
                for (int i = 0; i < reader.count; i++) {
                    free_book(&reader.library[i]);
                }
                printf("Exiting the E-Book Reader. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}