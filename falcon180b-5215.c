//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TITLE_LENGTH 100
#define MAX_DIRECTOR_LENGTH 50
#define MAX_ACTOR_LENGTH 50
#define MAX_GENRE_LENGTH 50
#define MAX_YEAR_LENGTH 10
#define MAX_RATING 5
#define MAX_REVIEW_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char director[MAX_DIRECTOR_LENGTH];
    char actor[MAX_ACTOR_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    char year[MAX_YEAR_LENGTH];
    int rating;
    char review[MAX_REVIEW_LENGTH];
} Movie;

void print_movie(Movie movie) {
    printf("Title: %s\n", movie.title);
    printf("Director: %s\n", movie.director);
    printf("Actor: %s\n", movie.actor);
    printf("Genre: %s\n", movie.genre);
    printf("Year: %s\n", movie.year);
    printf("Rating: %d\n", movie.rating);
    printf("Review: %s\n", movie.review);
}

int main() {
    Movie movie;
    char buffer[MAX_TITLE_LENGTH];
    char *token;

    // Prompt user for movie title
    printf("Enter movie title: ");
    fgets(buffer, MAX_TITLE_LENGTH, stdin);
    strtok(buffer, "\n");

    // Prompt user for movie details
    printf("Enter movie director: ");
    fgets(movie.director, MAX_DIRECTOR_LENGTH, stdin);
    strtok(movie.director, "\n");

    printf("Enter movie actor: ");
    fgets(movie.actor, MAX_ACTOR_LENGTH, stdin);
    strtok(movie.actor, "\n");

    printf("Enter movie genre: ");
    fgets(movie.genre, MAX_GENRE_LENGTH, stdin);
    strtok(movie.genre, "\n");

    printf("Enter movie year: ");
    fgets(movie.year, MAX_YEAR_LENGTH, stdin);
    strtok(movie.year, "\n");

    printf("Enter movie rating (0-5): ");
    scanf("%d", &movie.rating);

    printf("Enter movie review: ");
    fgets(movie.review, MAX_REVIEW_LENGTH, stdin);
    strtok(movie.review, "\n");

    // Print movie details
    printf("Movie details:\n");
    print_movie(movie);

    return 0;
}