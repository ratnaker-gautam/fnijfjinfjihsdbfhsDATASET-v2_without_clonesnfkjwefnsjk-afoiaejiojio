//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE_LEN 100
#define MAX_DIRECTOR_LEN 50
#define MAX_ACTORS_LEN 200
#define MAX_GENRE_LEN 50
#define MAX_RATING_VALUE 5
#define MAX_RATING_LEN 3

typedef struct movie {
    char title[MAX_TITLE_LEN];
    char director[MAX_DIRECTOR_LEN];
    char actors[MAX_ACTORS_LEN];
    char genre[MAX_GENRE_LEN];
    char rating[MAX_RATING_LEN];
    int rating_value;
} Movie;

int main() {
    Movie movie;
    char input[1000];
    int i, j, k;

    printf("Enter movie title: ");
    fgets(movie.title, MAX_TITLE_LEN, stdin);
    movie.title[strcspn(movie.title, "\n")] = '\0';

    printf("Enter movie director: ");
    fgets(movie.director, MAX_DIRECTOR_LEN, stdin);
    movie.director[strcspn(movie.director, "\n")] = '\0';

    printf("Enter movie actors (separated by commas): ");
    fgets(movie.actors, MAX_ACTORS_LEN, stdin);
    movie.actors[strcspn(movie.actors, "\n")] = '\0';

    printf("Enter movie genre: ");
    fgets(movie.genre, MAX_GENRE_LEN, stdin);
    movie.genre[strcspn(movie.genre, "\n")] = '\0';

    printf("Enter movie rating (out of 5): ");
    fgets(movie.rating, MAX_RATING_LEN, stdin);
    movie.rating[strcspn(movie.rating, "\n")] = '\0';

    movie.rating_value = atoi(movie.rating);

    printf("\nMovie Title: %s\n", movie.title);
    printf("Movie Director: %s\n", movie.director);
    printf("Movie Actors: %s\n", movie.actors);
    printf("Movie Genre: %s\n", movie.genre);
    printf("Movie Rating: %d\n", movie.rating_value);

    return 0;
}