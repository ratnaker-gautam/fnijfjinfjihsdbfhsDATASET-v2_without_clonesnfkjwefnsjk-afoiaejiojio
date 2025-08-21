//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the movie rating system
typedef enum {
    G,
    PG,
    PG13,
    R,
    NC17
} MovieRating;

// Define the movie struct
typedef struct {
    char *title;
    int year;
    MovieRating rating;
} Movie;

// Create a new movie
Movie *create_movie(char *title, int year, MovieRating rating) {
    Movie *movie = malloc(sizeof(Movie));
    if (movie == NULL) {
        return NULL;
    }

    movie->title = strdup(title);
    movie->year = year;
    movie->rating = rating;

    return movie;
}

// Free a movie
void free_movie(Movie *movie) {
    if (movie == NULL) {
        return;
    }

    free(movie->title);
    free(movie);
}

// Print a movie
void print_movie(Movie *movie) {
    if (movie == NULL) {
        return;
    }

    printf("%s (%d) - %d\n", movie->title, movie->year, movie->rating);
}

// Compare two movies
int compare_movies(const void *a, const void *b) {
    const Movie *movie1 = (const Movie *)a;
    const Movie *movie2 = (const Movie *)b;

    return strcmp(movie1->title, movie2->title);
}

// Get the movie rating from a string
MovieRating get_rating(char *rating) {
    if (strcmp(rating, "G") == 0) {
        return G;
    } else if (strcmp(rating, "PG") == 0) {
        return PG;
    } else if (strcmp(rating, "PG13") == 0) {
        return PG13;
    } else if (strcmp(rating, "R") == 0) {
        return R;
    } else if (strcmp(rating, "NC17") == 0) {
        return NC17;
    } else {
        return -1;
    }
}

// Get the movie rating from a user
MovieRating get_rating_from_user() {
    char rating[10];

    printf("Enter the movie rating (G, PG, PG13, R, NC17): ");
    scanf("%s", rating);

    return get_rating(rating);
}

// Main function
int main() {
    // Create an array of movies
    Movie *movies[] = {
        create_movie("The Shawshank Redemption", 1994, R),
        create_movie("The Godfather", 1972, R),
        create_movie("The Dark Knight", 2008, PG13),
        create_movie("12 Angry Men", 1957, PG),
        create_movie("Schindler's List", 1993, R)
    };

    // Sort the movies by title
    qsort(movies, sizeof(movies) / sizeof(Movie *), sizeof(Movie *), compare_movies);

    // Print the movies
    for (int i = 0; i < sizeof(movies) / sizeof(Movie *); i++) {
        print_movie(movies[i]);
    }

    // Free the movies
    for (int i = 0; i < sizeof(movies) / sizeof(Movie *); i++) {
        free_movie(movies[i]);
    }

    return 0;
}