//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the movie rating system
typedef enum {
    G,
    PG,
    PG13,
    R,
    NC17
} Rating;

// Create a struct to store movie information
typedef struct {
    char *title;
    Rating rating;
    int year;
} Movie;

// Create a function to print movie information
void printMovie(Movie movie) {
    printf("Title: %s\n", movie.title);
    printf("Rating: ");
    switch (movie.rating) {
        case G:
            printf("G\n");
            break;
        case PG:
            printf("PG\n");
            break;
        case PG13:
            printf("PG-13\n");
            break;
        case R:
            printf("R\n");
            break;
        case NC17:
            printf("NC-17\n");
            break;
    }
    printf("Year: %d\n", movie.year);
}

// Create a function to compare two movies by rating
int compareMovies(Movie movie1, Movie movie2) {
    return movie1.rating - movie2.rating;
}

// Create a function to sort an array of movies by rating
void sortMovies(Movie *movies, int numMovies) {
    qsort(movies, numMovies, sizeof(Movie), (int(*)(const void *, const void *))compareMovies);
}

// Create a function to print a list of movies
void printMovies(Movie *movies, int numMovies) {
    for (int i = 0; i < numMovies; i++) {
        printMovie(movies[i]);
        printf("\n");
    }
}

// Main function
int main() {
    // Create an array of movies
    Movie movies[] = {
        {"The Shawshank Redemption", PG13, 1994},
        {"The Godfather", R, 1972},
        {"The Dark Knight", PG13, 2008},
        {"12 Angry Men", PG, 1957},
        {"Schindler's List", R, 1993}
    };

    // Sort the movies by rating
    sortMovies(movies, 5);

    // Print the sorted list of movies
    printMovies(movies, 5);

    return 0;
}