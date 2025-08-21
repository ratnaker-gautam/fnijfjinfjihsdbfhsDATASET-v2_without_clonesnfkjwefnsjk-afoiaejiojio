//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100

typedef struct {
    int id;
    char title[MAX_TITLE_LENGTH];
} Book;

// Function prototypes
void initializeLibrary(Book library[], int count);
int binarySearch(Book library[], int count, const char* title);
void displayResult(int index, Book library[], const char* title);
void displayTitles(Book library[], int count);

int main() {
    // A mystical library containing books
    Book library[MAX_BOOKS];
    int bookCount = 10; // You can dynamically adjust this number as per your creative inclinations

    // Initialize the library with sorted books
    initializeLibrary(library, bookCount);

    // The search begins in this enchanting digital realm
    char searchTitle[MAX_TITLE_LENGTH];
    printf("Welcome to the Mystical Library!\n");
    printf("Here are the enchanting titles available for your perusal:\n");
    displayTitles(library, bookCount);

    printf("\nEnter the title of the book you wish to find: ");
    fgets(searchTitle, MAX_TITLE_LENGTH, stdin);
    // Remove newline character from title
    size_t len = strlen(searchTitle);
    if (len > 0 && searchTitle[len - 1] == '\n') {
        searchTitle[len - 1] = '\0';
    }

    // Conduct binary search
    int index = binarySearch(library, bookCount, searchTitle);
    
    // Display the result of the search
    displayResult(index, library, searchTitle);

    return 0;
}

void initializeLibrary(Book library[], int count) {
    // Populate the library with different book titles
    const char *titles[] = {
        "A Journey Through Time",
        "C Programming for Beginners",
        "Dreams of the Digital Forest",
        "Exploration of the Unknown",
        "Mysteries of the Cosmos",
        "Pixels and Painters",
        "Secrets of the Ancient Code",
        "The Art of Computer Programming",
        "Tales from the Far Future",
        "Wisdom of the Ages"
    };

    for (int i = 0; i < count; i++) {
        library[i].id = i + 1; // Assigning an ID to each book
        strncpy(library[i].title, titles[i], MAX_TITLE_LENGTH);
    }
}

int binarySearch(Book library[], int count, const char* title) {
    int left = 0;
    int right = count - 1;

    // Algorithmic dance of searching through the sorted library titles
    while (left <= right) {
        int mid = left + (right - left) / 2;

        int comparison = strcmp(library[mid].title, title);
        if (comparison == 0) {
            return mid; // Book found!
        }
        else if (comparison < 0) {
            left = mid + 1; // Book may be on the right side
        }
        else {
            right = mid - 1; // Book may be on the left side
        }
    }
    
    return -1; // Book not found
}

void displayResult(int index, Book library[], const char* title) {
    if (index != -1) {
        printf("Huzzah! The book '%s' is located at index %d in our library.\n", title, index);
    } else {
        printf("Alas! The book '%s' could not be found in the mystical library.\n", title);
    }
}

void displayTitles(Book library[], int count) {
    // Show all available titles
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", library[i].id, library[i].title);
    }
}