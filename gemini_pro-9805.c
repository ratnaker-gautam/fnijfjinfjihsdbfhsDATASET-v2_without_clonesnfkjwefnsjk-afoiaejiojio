//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store movie information
typedef struct Movie {
    char title[100];
    int year;
    float rating;
} Movie;

// Function to compare two movies by their ratings
int compareMovies(const void* a, const void* b) {
    Movie* movie1 = (Movie*)a;
    Movie* movie2 = (Movie*)b;

    if (movie1->rating < movie2->rating) {
        return -1;
    } else if (movie1->rating > movie2->rating) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print a movie's information
void printMovie(Movie* movie) {
    printf("%s (%d) - %.1f\n", movie->title, movie->year, movie->rating);
}

// Main function
int main() {
    // Initialize an array of movies
    Movie movies[] = {
        {"The Godfather", 1972, 9.2},
        {"The Shawshank Redemption", 1994, 9.3},
        {"The Dark Knight", 2008, 9.0},
        {"12 Angry Men", 1957, 9.0},
        {"Schindler's List", 1993, 9.1},
        {"Pulp Fiction", 1994, 8.9},
        {"Forrest Gump", 1994, 8.8},
        {"The Matrix", 1999, 8.7},
        {"Fight Club", 1999, 8.8},
        {"The Lord of the Rings: The Fellowship of the Ring", 2001, 8.8}
    };

    // Sort the movies by their ratings
    qsort(movies, sizeof(movies) / sizeof(Movie), sizeof(Movie), compareMovies);

    // Print the top 10 movies
    printf("Top 10 Movies:\n");
    for (int i = 0; i < 10; i++) {
        printMovie(&movies[i]);
    }

    return 0;
}