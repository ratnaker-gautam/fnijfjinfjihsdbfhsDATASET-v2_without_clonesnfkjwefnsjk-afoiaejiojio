//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TITLE_LEN 100
#define MAX_DIRECTOR_LEN 50
#define MAX_ACTORS_LEN 200
#define MAX_GENRES_LEN 50
#define MAX_PLOT_LEN 200
#define MAX_RATING 5
#define MAX_REVIEWS 50

typedef struct {
    char title[MAX_TITLE_LEN];
    char director[MAX_DIRECTOR_LEN];
    char actors[MAX_ACTORS_LEN];
    char genres[MAX_GENRES_LEN];
    char plot[MAX_PLOT_LEN];
    int rating;
    int num_reviews;
    char reviews[MAX_REVIEWS][MAX_PLOT_LEN];
} Movie;

void print_movie(Movie *movie) {
    printf("Title: %s\n", movie->title);
    printf("Director: %s\n", movie->director);
    printf("Actors: %s\n", movie->actors);
    printf("Genres: %s\n", movie->genres);
    printf("Plot: %s\n", movie->plot);
    printf("Rating: %d\n", movie->rating);
    printf("Number of Reviews: %d\n", movie->num_reviews);
    for (int i = 0; i < movie->num_reviews; i++) {
        printf("Review %d: %s\n", i+1, movie->reviews[i]);
    }
}

int main() {
    Movie movie;
    strcpy(movie.title, "The Shawshank Redemption");
    strcpy(movie.director, "Frank Darabont");
    strcpy(movie.actors, "Tim Robbins, Morgan Freeman");
    strcpy(movie.genres, "Drama, Crime");
    strcpy(movie.plot, "Two imprisoned men bond over a number of years, finding solace and eventual redemption through acts of common decency.");
    movie.rating = 5;
    movie.num_reviews = 3;
    strcpy(movie.reviews[0], "This movie is a masterpiece. The acting is superb and the story is incredibly moving.");
    strcpy(movie.reviews[1], "I can't believe I waited so long to watch this film. It's easily one of the best movies I've ever seen.");
    strcpy(movie.reviews[2], "I'm not usually a fan of dramas, but this movie completely blew me away. It's a must-watch for anyone who loves great storytelling.");
    print_movie(&movie);
    return 0;
}