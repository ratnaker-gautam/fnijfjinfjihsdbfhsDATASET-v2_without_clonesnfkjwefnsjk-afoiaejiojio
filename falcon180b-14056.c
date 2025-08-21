//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RATINGS 10

typedef struct {
    char title[50];
    char director[50];
    char actors[100];
    int runtime;
    int ratings[MAX_RATINGS];
    int num_ratings;
} Movie;

void print_movie(Movie *movie) {
    printf("Title: %s\n", movie->title);
    printf("Director: %s\n", movie->director);
    printf("Actors: %s\n", movie->actors);
    printf("Runtime: %d minutes\n", movie->runtime);
    printf("Ratings:\n");
    for (int i = 0; i < movie->num_ratings; i++) {
        printf("%d stars\n", movie->ratings[i]);
    }
}

int main() {
    Movie movie;
    strcpy(movie.title, "The Shawshank Redemption");
    strcpy(movie.director, "Frank Darabont");
    strcpy(movie.actors, "Tim Robbins, Morgan Freeman");
    movie.runtime = 142;
    movie.num_ratings = 0;

    // Add some ratings
    add_rating(&movie, 5);
    add_rating(&movie, 4);
    add_rating(&movie, 5);
    add_rating(&movie, 3);

    print_movie(&movie);

    return 0;
}

void add_rating(Movie *movie, int rating) {
    if (movie->num_ratings >= MAX_RATINGS) {
        printf("Cannot add rating, maximum ratings reached.\n");
        return;
    }
    movie->ratings[movie->num_ratings] = rating;
    movie->num_ratings++;
}