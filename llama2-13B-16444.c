//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100
#define SWAP_COUNT 10000

// Structure to represent a book
typedef struct {
    char title[50];
    char author[50];
    int publication_year;
} book_t;

// Function to sort an array of books based on publication year
void sort_books(book_t arr[], int size) {
    int i, j, k;
    book_t temp;

    // Initialize swap count
    int swap_count = 0;

    // Sorting algorithm
    for (i = 0; i < size - 1; i++) {
        // Find the smallest element
        for (j = i + 1; j < size; j++) {
            if (arr[i].publication_year > arr[j].publication_year) {
                // Swap the elements
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;

                // Increment swap count
                swap_count++;
            }
        }
    }

    // Print the sorted array
    for (i = 0; i < size; i++) {
        printf("%s by %s was published in %d\n", arr[i].title, arr[i].author, arr[i].publication_year);
    }

    // Print the swap count
    printf("\nSwap count: %d\n", swap_count);
}

int main() {
    // Create an array of books
    book_t arr[MAX_ARRAY_SIZE] = {
        {"To Kill a Mockingbird", "Harper Lee", 1960},
        {"The Great Gatsby", "F. Scott Fitzgerald", 1925},
        {"Pride and Prejudice", "Jane Austen", 1813},
        {"The Catcher in the Rye", "J.D. Salinger", 1951},
        {"The Lord of the Rings", "J.R.R. Tolkien", 1954},
        {"The Hitchhiker's Guide to the Galaxy", "Douglas Adams", 1979},
        {"The Hunger Games", "Suzanne Collins", 2008},
        {"The Handmaid's Tale", "Margaret Atwood", 1985},
        {"The Alchemist", "Paulo Coelho", 1988},
        {"The Da Vinci Code", "Dan Brown", 2003}
    };

    // Sort the array of books based on publication year
    sort_books(arr, sizeof(arr) / sizeof(arr[0]));

    return 0;
}