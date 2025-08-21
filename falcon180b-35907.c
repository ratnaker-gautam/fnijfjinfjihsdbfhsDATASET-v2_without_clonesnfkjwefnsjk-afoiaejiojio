//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_MOVIES 100
#define MAX_GENRES 10
#define MAX_DIRECTORS 20
#define MAX_ACTORS 30
#define MAX_RATINGS 5

typedef struct {
    char title[50];
    char genre[10];
    char director[20];
    char actors[30];
    int ratings[MAX_RATINGS];
    int numRatings;
} Movie;

void printMovie(Movie movie) {
    printf("Title: %s\n", movie.title);
    printf("Genre: %s\n", movie.genre);
    printf("Director: %s\n", movie.director);
    printf("Actors: %s\n", movie.actors);
    printf("Ratings:\n");
    for (int i = 0; i < movie.numRatings; i++) {
        printf("%d stars\n", movie.ratings[i]);
    }
}

int main() {
    Movie movies[MAX_MOVIES];
    int numMovies = 0;

    // Add a movie
    strcpy(movies[numMovies].title, "The Shawshank Redemption");
    strcpy(movies[numMovies].genre, "Drama");
    strcpy(movies[numMovies].director, "Frank Darabont");
    strcpy(movies[numMovies].actors, "Tim Robbins, Morgan Freeman");
    movies[numMovies].numRatings = 0;
    numMovies++;

    // Rate a movie
    rateMovie(movies[0], 5);

    // Print all movies
    for (int i = 0; i < numMovies; i++) {
        printMovie(movies[i]);
    }

    return 0;
}

void rateMovie(Movie movie, int rating) {
    if (movie.numRatings >= MAX_RATINGS) {
        printf("Sorry, this movie has reached the maximum number of ratings.\n");
        return;
    }
    movie.ratings[movie.numRatings] = rating;
    movie.numRatings++;
}