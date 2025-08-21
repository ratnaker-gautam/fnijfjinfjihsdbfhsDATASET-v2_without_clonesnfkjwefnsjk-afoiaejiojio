//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A love story woven into our little metadata extractor.
typedef struct {
    char title[100];
    char author[100];
    char year[5];
    char genre[50];
    char description[255];
} RomanticBook;

// A function to express our love for books
void display_love_letter(RomanticBook book) {
    printf("My Dearest Book,\n\n");
    printf("You are a joyful whisper in the silence of my heart.\n");
    printf("Your title: %s\n", book.title);
    printf("Written with love by: %s\n", book.author);
    printf("In the enchanting year: %s\n", book.year);
    printf("Belonging to the genre: %s\n", book.genre);
    printf("Description of your essence: %s\n\n", book.description);
    printf("Forever cherished,\n");
    printf("Your humble admirer.\n");
}

// A gentle function to create a new RomanticBook
RomanticBook create_romantic_book(const char *title, const char *author, 
                                   const char *year, const char *genre, 
                                   const char *description) {
    RomanticBook book;
    
    strncpy(book.title, title, sizeof(book.title) - 1);
    strncpy(book.author, author, sizeof(book.author) - 1);
    strncpy(book.year, year, sizeof(book.year) - 1);
    strncpy(book.genre, genre, sizeof(book.genre) - 1);
    strncpy(book.description, description, sizeof(book.description) - 1);
    
    // Ensuring the end of the strings with a null character
    book.title[sizeof(book.title) - 1] = '\0';
    book.author[sizeof(book.author) - 1] = '\0';
    book.year[sizeof(book.year) - 1] = '\0';
    book.genre[sizeof(book.genre) - 1] = '\0';
    book.description[sizeof(book.description) - 1] = '\0';
    
    return book;
}

// A dazzling snippet to read and display metadata weaved with love
void metadata_extractor() {
    printf("Welcome to the Romantic Metadata Extractor!\n\n");
    
    // Let's gather our beloved book's details
    RomanticBook myRomanticBook = create_romantic_book(
        "Pride and Prejudice",
        "Jane Austen",
        "1813",
        "Romance",
        "A tale of love and social standing that captures the essence of human emotion."
    );
    
    // Display the love letter with the book's essence
    display_love_letter(myRomanticBook);
}

// The garden where the program blooms
int main() {
    metadata_extractor();
    
    return 0;
}