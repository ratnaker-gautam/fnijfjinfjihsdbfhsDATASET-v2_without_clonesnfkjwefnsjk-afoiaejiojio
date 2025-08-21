//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_TITLE_LENGTH 100
#define MAX_DIRECTOR_LENGTH 50
#define MAX_ACTOR_LENGTH 50
#define MAX_GENRE_LENGTH 50
#define MAX_RATING 10
#define MAX_REVIEW_LENGTH 500

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char director[MAX_DIRECTOR_LENGTH];
    char actor[MAX_ACTOR_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    int rating;
    char review[MAX_REVIEW_LENGTH];
} Movie;

void print_movie(Movie movie) {
    printf("Title: %s\n", movie.title);
    printf("Director: %s\n", movie.director);
    printf("Actor: %s\n", movie.actor);
    printf("Genre: %s\n", movie.genre);
    printf("Rating: %d\n", movie.rating);
    printf("Review: %s\n", movie.review);
}

int main() {
    int num_movies;
    printf("How many movies would you like to rate? ");
    scanf("%d", &num_movies);

    Movie movies[num_movies];

    for (int i = 0; i < num_movies; i++) {
        printf("Movie %d:\n", i+1);
        printf("Title: ");
        scanf("%s", movies[i].title);
        printf("Director: ");
        scanf("%s", movies[i].director);
        printf("Actor: ");
        scanf("%s", movies[i].actor);
        printf("Genre: ");
        scanf("%s", movies[i].genre);
        printf("Rating (1-10): ");
        scanf("%d", &movies[i].rating);
        printf("Review (up to 500 characters): ");
        fgets(movies[i].review, MAX_REVIEW_LENGTH, stdin);
        movies[i].review[strcspn(movies[i].review, "\n")] = '\0';
    }

    return 0;
}