//Gemma-7B DATASET v1.0 Category: Movie Rating System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store movie ratings
typedef struct MovieRating {
    char title[50];
    int rating;
    char genre[50];
} MovieRating;

// Function to compare movies by rating
int compareMoviesByRating(MovieRating* a, MovieRating* b) {
    return a->rating - b->rating;
}

// Function to compare movies by title
int compareMoviesByTitle(MovieRating* a, MovieRating* b) {
    return strcmp(a->title, b->title);
}

// Function to compare movies by genre
int compareMoviesByGenre(MovieRating* a, MovieRating* b) {
    return strcmp(a->genre, b->genre);
}

// Main function
int main() {
    // Create an array of movie ratings
    MovieRating movies[] = {
        {"The Shawshank Redemption", 9, "Drama"},
        {"The Godfather", 9, "Crime"},
        {"The Dark Knight Rises", 8, "Action"},
        {"The Matrix Reloaded", 7, "Sci-Fi"},
        {"Spider-Man", 6, "Superhero"}
    };

    // Sort the movies by rating
    qsort(movies, 5, sizeof(MovieRating), compareMoviesByRating);

    // Print the sorted movies
    for (int i = 0; i < 5; i++) {
        printf("%s (%d) - %s\n", movies[i].title, movies[i].rating, movies[i].genre);
    }

    // Sort the movies by title
    qsort(movies, 5, sizeof(MovieRating), compareMoviesByTitle);

    // Print the sorted movies
    for (int i = 0; i < 5; i++) {
        printf("%s (%d) - %s\n", movies[i].title, movies[i].rating, movies[i].genre);
    }

    // Sort the movies by genre
    qsort(movies, 5, sizeof(MovieRating), compareMoviesByGenre);

    // Print the sorted movies
    for (int i = 0; i < 5; i++) {
        printf("%s (%d) - %s\n", movies[i].title, movies[i].rating, movies[i].genre);
    }

    return 0;
}