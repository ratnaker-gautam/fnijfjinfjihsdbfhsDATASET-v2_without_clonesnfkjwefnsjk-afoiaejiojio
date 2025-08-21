//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Define a struct to represent our data
struct artwork {
    char title[50];
    char artist[50];
    int year;
};

// Define a function to sort our data
void sort_artwork(struct artwork arr[], int n) {
    int i, j, min;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            // Find the smallest element
            min = i;
            for (int k = j + 1; k < n; k++) {
                if (strcmp(arr[k].title, arr[min].title) < 0) {
                    min = k;
                }
            }
            // Swap the smallest element with the current element
            struct artwork temp = arr[i];
            arr[i] = arr[min];
            arr[min] = temp;
        }
    }
}

// Define a function to print our sorted data
void print_artwork(struct artwork arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%s by %s (%d)\n", arr[i].title, arr[i].artist, arr[i].year);
    }
}

int main() {
    // Define our data
    struct artwork arr[5] = {
        {"The Starry Night", "Vincent van Gogh", 1889},
        {"The Scream", "Edvard Munch", 1893},
        {"The Mona Lisa", "Leonardo da Vinci", 1503},
        {"Guernica", "Pablo Picasso", 1937},
        {"The Persistence of Memory", "Salvador Dali", 1931}
    };

    // Sort our data
    sort_artwork(arr, 5);

    // Print our sorted data
    print_artwork(arr, 5);

    return 0;
}