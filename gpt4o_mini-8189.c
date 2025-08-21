//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 5
#define MAX_BOOKS 3
#define MAX_READING_LENGTH 200

typedef struct {
    char title[50];
    char content[MAX_READING_LENGTH];
    int ratings[MAX_USERS];
    int numberOfRatings;
} Book;

typedef struct {
    char username[20];
    int userId;
} User;

void initializeBooks(Book books[]) {
    strcpy(books[0].title, "C Programming Language");
    strcpy(books[0].content, "C is a general-purpose programming language... (C content here)");
    books[0].numberOfRatings = 0;

    strcpy(books[1].title, "Effective C");
    strcpy(books[1].content, "Effective C teaches you proper C programming techniques... (Effective C content here)");
    books[1].numberOfRatings = 0;

    strcpy(books[2].title, "The C Programming Language – A Book Review");
    strcpy(books[2].content, "A review of the famous C Programming book... (Review content here)");
    books[2].numberOfRatings = 0;
}

int addRating(Book* book, int userId, int rating) {
    if (book->numberOfRatings >= MAX_USERS) {
        printf("Maximum ratings reached for '%s'.\n", book->title);
        return 0;
    }
    
    book->ratings[book->numberOfRatings] = rating;
    book->numberOfRatings++;
    return 1;
}

void displayBooks(Book books[], int count) {
    printf("Available Books:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, books[i].title);
    }
}

void readBook(const Book* book) {
    printf("\nReading '%s':\n%s\n", book->title, book->content);
}

void showAverageRating(const Book* book) {
    if (book->numberOfRatings == 0) {
        printf("No ratings yet for '%s'.\n", book->title);
        return;
    }

    int sum = 0;
    for (int i = 0; i < book->numberOfRatings; i++) {
        sum += book->ratings[i];
    }
    printf("Average rating for '%s': %.2f\n", book->title, (float)sum / book->numberOfRatings);
}

int main() {
    User users[MAX_USERS] = {
        {"Alice", 1},
        {"Bob", 2},
        {"Charlie", 3},
        {"Dana", 4},
        {"Evan", 5}
    };
    
    Book books[MAX_BOOKS];
    initializeBooks(books);
    
    int choice, userId, rating;
    
    printf("Welcome to the Multiplayer Ebook Reader!\n");
    displayBooks(books, MAX_BOOKS);

    while (1) {
        printf("\nChoose a book to read (1-%d) or 0 to exit: ", MAX_BOOKS);
        scanf("%d", &choice);
        
        if (choice == 0) break;
        if (choice < 1 || choice > MAX_BOOKS) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }
        
        printf("You selected: %s\n", books[choice - 1].title);
        readBook(&books[choice - 1]);
        
        printf("Rate this book (1-5): ");
        scanf("%d", &rating);
        if (rating < 1 || rating > 5) {
            printf("Invalid rating! Must be between 1 and 5.\n");
            continue;
        }
        
        userId = (choice - 1) % MAX_USERS; // For demo purposes
        if (addRating(&books[choice - 1], userId, rating)) {
            printf("Thank you for rating!\n");
        }
        
        showAverageRating(&books[choice - 1]);
    }
    
    printf("Exiting the Ebook Reader. Goodbye!\n");
    return 0;
}