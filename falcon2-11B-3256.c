//Falcon2-11B DATASET v1.0 Category: Movie Rating System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIE_NAME_LENGTH 50
#define MAX_RATING_LENGTH 3

typedef struct {
    char movieName[MAX_MOVIE_NAME_LENGTH];
    int rating;
} Movie;

Movie movies[100];
int numMovies = 0;

void addMovie(char* movieName, int rating) {
    if (numMovies >= 100) {
        printf("Error: Too many movies added.\n");
        return;
    }
    strncpy(movies[numMovies].movieName, movieName, MAX_MOVIE_NAME_LENGTH);
    movies[numMovies].rating = rating;
    numMovies++;
}

void displayMovies() {
    printf("Movies:\n");
    for (int i = 0; i < numMovies; i++) {
        printf("%-20s %d\n", movies[i].movieName, movies[i].rating);
    }
}

int main() {
    int numMoviesAdded = 0;
    char movieName[MAX_MOVIE_NAME_LENGTH];
    int rating;

    while (numMoviesAdded < 10) {
        printf("Enter movie name (or 'q' to quit): ");
        fgets(movieName, MAX_MOVIE_NAME_LENGTH, stdin);
        if (strcmp(movieName, "q") == 0) {
            break;
        }
        printf("Enter rating (1-5): ");
        fgets(movieName, MAX_RATING_LENGTH, stdin);
        rating = atoi(movieName);
        if (rating < 1 || rating > 5) {
            printf("Error: Invalid rating. Please enter a number between 1 and 5.\n");
            continue;
        }
        addMovie(movieName, rating);
        numMoviesAdded++;
    }

    if (numMoviesAdded == 0) {
        printf("Error: No movies added.\n");
        return 1;
    }

    displayMovies();

    return 0;
}