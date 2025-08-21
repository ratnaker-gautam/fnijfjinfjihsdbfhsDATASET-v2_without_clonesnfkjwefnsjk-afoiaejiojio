//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Movie rating system
typedef enum {
    G,
    PG,
    PG13,
    R,
    NC17
} Rating;

// Movie struct
typedef struct {
    char *title;
    int year;
    Rating rating;
} Movie;

// Function to print movie info
void print_movie(Movie *movie) {
    printf("%s (%d) - %s\n", movie->title, movie->year, movie->rating == G ? "G" : movie->rating == PG ? "PG" : movie->rating == PG13 ? "PG-13" : movie->rating == R ? "R" : "NC-17");
}

// Function to compare movies by rating
int compare_movies(const void *a, const void *b) {
    const Movie *movie1 = (const Movie *)a;
    const Movie *movie2 = (const Movie *)b;
    return movie1->rating - movie2->rating;
}

// Main function
int main() {
    // Create an array of movies
    Movie movies[] = {
        {"The Shawshank Redemption", 1994, PG13},
        {"The Godfather", 1972, R},
        {"The Dark Knight", 2008, PG13},
        {"12 Angry Men", 1957, PG},
        {"Schindler's List", 1993, R},
        {"The Lord of the Rings: The Return of the King", 2003, PG13},
        {"Pulp Fiction", 1994, R},
        {"Forrest Gump", 1994, PG13},
        {"The Matrix", 1999, R},
        {"Star Wars: Episode V - The Empire Strikes Back", 1980, PG},
    };

    // Print the original array of movies
    printf("Original array of movies:\n");
    for (int i = 0; i < 10; i++) {
        print_movie(&movies[i]);
    }

    // Sort the array of movies by rating
    qsort(movies, 10, sizeof(Movie), compare_movies);

    // Print the sorted array of movies
    printf("\nSorted array of movies by rating:\n");
    for (int i = 0; i < 10; i++) {
        print_movie(&movies[i]);
    }

    return 0;
}