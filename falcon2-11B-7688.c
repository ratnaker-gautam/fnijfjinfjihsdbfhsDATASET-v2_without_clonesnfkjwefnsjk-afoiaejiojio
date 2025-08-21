//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: standalone
#include <stdio.h>
#include <string.h>

// Define the library structure
struct Library {
    char name[100];
    int size;
};

// Function to add a book to the library
void addBook(struct Library* library, char* bookName, int quantity) {
    if (library->size + quantity > 100) {
        printf("Library is full. Cannot add more books.\n");
    } else {
        for (int i = 0; i < quantity; i++) {
            strcpy(library->name + library->size + i, bookName);
        }
        library->size += quantity;
    }
}

// Function to remove a book from the library
void removeBook(struct Library* library, char* bookName, int quantity) {
    if (library->size < quantity) {
        printf("Not enough books to remove.\n");
    } else {
        for (int i = 0; i < quantity; i++) {
            strcpy(library->name + library->size - quantity + i, bookName);
        }
        library->size -= quantity;
    }
}

// Function to display the books in the library
void displayLibrary(struct Library* library) {
    printf("Library: %s\n", library->name);
    for (int i = 0; i < library->size; i++) {
        printf("%s - %d\n", library->name + i, library->size - i);
    }
}

int main() {
    struct Library library = {"Library", 0};

    // Add books to the library
    addBook(&library, "Harry Potter", 5);
    addBook(&library, "Lord of the Rings", 3);
    addBook(&library, "To Kill a Mockingbird", 2);

    // Display the books in the library
    displayLibrary(&library);

    // Remove books from the library
    removeBook(&library, "Harry Potter", 3);
    removeBook(&library, "To Kill a Mockingbird", 1);

    // Display the books in the library again
    displayLibrary(&library);

    return 0;
}