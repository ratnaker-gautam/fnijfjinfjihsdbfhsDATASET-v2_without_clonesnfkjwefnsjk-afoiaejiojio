//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE_LENGTH 100
#define MAX_DIRECTOR_LENGTH 50
#define MAX_ACTORS_LENGTH 200
#define MAX_GENRE_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 500
#define MAX_RATING 5
#define MAX_REVIEWS 10

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char director[MAX_DIRECTOR_LENGTH];
    char actors[MAX_ACTORS_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int rating;
    int num_reviews;
    char reviews[MAX_REVIEWS][MAX_DESCRIPTION_LENGTH];
} Movie;

void print_movie(Movie *movie) {
    printf("Title: %s\n", movie->title);
    printf("Director: %s\n", movie->director);
    printf("Actors: %s\n", movie->actors);
    printf("Genre: %s\n", movie->genre);
    printf("Description: %s\n", movie->description);
    printf("Rating: %d\n", movie->rating);
    printf("Number of Reviews: %d\n", movie->num_reviews);
    for (int i = 0; i < movie->num_reviews; i++) {
        printf("Review %d: %s\n", i + 1, movie->reviews[i]);
    }
}

void add_review(Movie *movie, char *review) {
    if (movie->num_reviews >= MAX_REVIEWS) {
        printf("Error: Maximum number of reviews reached.\n");
        return;
    }
    strcpy(movie->reviews[movie->num_reviews], review);
    movie->num_reviews++;
}

int main() {
    Movie movie;
    strcpy(movie.title, "The Shawshank Redemption");
    strcpy(movie.director, "Frank Darabont");
    strcpy(movie.actors, "Tim Robbins, Morgan Freeman, Bob Gunton");
    strcpy(movie.genre, "Drama");
    strcpy(movie.description, "Two imprisoned men bond over a number of years, finding solace and eventual redemption through acts of common decency.");
    movie.rating = 4;
    movie.num_reviews = 0;

    add_review(&movie, "Amazing movie, a must-watch for everyone!");
    add_review(&movie, "I loved the chemistry between the actors. Highly recommended!");

    print_movie(&movie);

    return 0;
}