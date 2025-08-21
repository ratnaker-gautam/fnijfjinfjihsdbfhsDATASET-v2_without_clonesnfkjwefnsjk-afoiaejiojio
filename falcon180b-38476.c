//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE_LEN 100
#define MAX_DIRECTOR_LEN 50
#define MAX_ACTOR_LEN 50
#define MAX_GENRE_LEN 20
#define MAX_RATING 5
#define MAX_NUM_ACTORS 10
#define MAX_NUM_GENRES 3

typedef struct {
    char title[MAX_TITLE_LEN];
    char director[MAX_DIRECTOR_LEN];
    char actor[MAX_NUM_ACTORS][MAX_ACTOR_LEN];
    int num_actors;
    char genre[MAX_NUM_GENRES][MAX_GENRE_LEN];
    int num_genres;
    int rating;
} Movie;

void print_movie(Movie* movie) {
    printf("Title: %s\n", movie->title);
    printf("Director: %s\n", movie->director);
    printf("Actors:\n");
    for (int i = 0; i < movie->num_actors; i++) {
        printf("- %s\n", movie->actor[i]);
    }
    printf("Genres:\n");
    for (int i = 0; i < movie->num_genres; i++) {
        printf("- %s\n", movie->genre[i]);
    }
    printf("Rating: %d\n", movie->rating);
}

int main() {
    Movie movie;
    strcpy(movie.title, "The Shawshank Redemption");
    strcpy(movie.director, "Frank Darabont");
    strcpy(movie.actor[0], "Tim Robbins");
    strcpy(movie.actor[1], "Morgan Freeman");
    movie.num_actors = 2;
    strcpy(movie.genre[0], "Drama");
    strcpy(movie.genre[1], "Crime");
    movie.num_genres = 2;
    movie.rating = 4;

    print_movie(&movie);

    return 0;
}