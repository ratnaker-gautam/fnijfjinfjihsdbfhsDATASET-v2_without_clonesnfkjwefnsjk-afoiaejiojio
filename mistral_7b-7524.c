//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOVIES 100
#define MAX_NAME_LENGTH 50
#define MAX_RATING_LENGTH 4
#define MAX_GENRE_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char rating[MAX_RATING_LENGTH];
    char genre[MAX_GENRE_LENGTH];
} Movie;

void initMovies(Movie movies[], int numMovies) {
    for (int i = 0; i < numMovies; i++) {
        movies[i].name[0] = '\0';
        movies[i].rating[0] = '\0';
        movies[i].genre[0] = '\0';
    }
}

void printMovie(Movie movie) {
    printf("%s (%s) - Rating: %s\n", movie.name, movie.genre, movie.rating);
}

void readMovie(Movie *movie) {
    char name[MAX_NAME_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    char rating[MAX_RATING_LENGTH];

    printf("Enter movie name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';
    strcpy(movie->name, name);

    printf("Enter movie genre: ");
    fgets(genre, sizeof(genre), stdin);
    genre[strcspn(genre, "\n")] = '\0';
    strcpy(movie->genre, genre);

    printf("Enter movie rating (e.g. 3.5): ");
    fgets(rating, sizeof(rating), stdin);
    rating[strcspn(rating, "\n")] = '\0';
    strcpy(movie->rating, rating);

    for (int i = 0; i < strlen(movie->rating); i++) {
        if (isdigit(movie->rating[i])) {
            movie->rating[i] = movie->rating[i] - '0' + '0' + (movie->rating[i+1]-'0')/10.0;
            if (i < strlen(movie->rating)-1) {
                movie->rating[i+1] = '\0';
            }
        }
    }
}

int main() {
    Movie movies[MAX_MOVIES];
    int numMovies = 0;

    initMovies(movies, MAX_MOVIES);

    while (numMovies < MAX_MOVIES && fgetc(stdin) != EOF) {
        Movie newMovie;
        readMovie(&newMovie);
        strcpy(movies[numMovies].name, newMovie.name);
        strcpy(movies[numMovies].genre, newMovie.genre);
        strcpy(movies[numMovies].rating, newMovie.rating);
        numMovies++;
    }

    printf("\nMovie Collection:\n");

    for (int i = 0; i < numMovies; i++) {
        printMovie(movies[i]);
    }

    return 0;
}