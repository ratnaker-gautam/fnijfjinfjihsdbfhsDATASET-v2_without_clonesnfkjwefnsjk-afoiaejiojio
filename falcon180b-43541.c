//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a book
typedef struct {
    char title[100];
    char author[100];
    int num_pages;
} Book;

// Function to read a book
void read_book(Book* b) {
    printf("Reading %s by %s (%d pages)\n", b->title, b->author, b->num_pages);
}

// Function to calculate the average number of pages read per day
double avg_pages_per_day(int num_days, int total_pages) {
    return (double)total_pages / num_days;
}

int main() {
    // Initialize an array of books
    Book books[] = {{"The Catcher in the Rye", "J.D. Salinger", 277},
                    {"To Kill a Mockingbird", "Harper Lee", 281},
                    {"Pride and Prejudice", "Jane Austen", 279}};

    // Initialize variables
    int num_books = sizeof(books) / sizeof(Book);
    int num_days = 30;
    int total_pages = 0;

    // Loop through each book and add up the total number of pages
    for (int i = 0; i < num_books; i++) {
        total_pages += books[i].num_pages;
    }

    // Calculate the average number of pages read per day
    double avg_pages_per_day_val = avg_pages_per_day(num_days, total_pages);

    // Print the results
    printf("Total number of pages: %d\n", total_pages);
    printf("Average number of pages read per day: %.2f\n", avg_pages_per_day_val);

    // Loop through each book and print its details
    for (int i = 0; i < num_books; i++) {
        read_book(&books[i]);
    }

    return 0;
}