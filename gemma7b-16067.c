//Gemma-7B DATASET v1.0 Category: Movie Rating System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store movie information
typedef struct movie {
    char title[50];
    int year;
    float rating;
} movie;

// Function to compare movies by rating
int compareMoviesByRating(movie a, movie b) {
    return (int)(a.rating - b.rating);
}

// Function to compare movies by title
int compareMoviesByTitle(movie a, movie b) {
    return strcmp(a.title, b.title);
}

// Function to print movie information
void printMovieInfo(movie m) {
    printf("Title: %s\n", m.title);
    printf("Year: %d\n", m.year);
    printf("Rating: %.1f\n", m.rating);
}

int main() {
    // Create an array of movies
    movie movies[] = {
        {"The Shawshank Redemption", 1994, 9.3},
        {"The Godfather Part II", 1974, 9.2},
        {"The Dark Knight", 2008, 9.0},
        {"The Lord of the Flies", 1994, 8.2},
        {"The Matrix Reloaded", 2003, 8.0}
    };

    // Sort the movies by rating in descending order
    qsort(movies, 5, sizeof(movie), compareMoviesByRating);

    // Print the sorted movies
    for (int i = 0; i < 5; i++) {
        printMovieInfo(movies[i]);
    }

    // Sort the movies by title in alphabetical order
    qsort(movies, 5, sizeof(movie), compareMoviesByTitle);

    // Print the sorted movies
    for (int i = 0; i < 5; i++) {
        printMovieInfo(movies[i]);
    }

    return 0;
}