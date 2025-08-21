//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_TITLE_LENGTH 100
#define MAX_DIRECTOR_LENGTH 50
#define MAX_CAST_LENGTH 100
#define MAX_GENRE_LENGTH 50
#define MAX_RATING 5
#define MAX_REVIEW_LENGTH 200
#define MAX_NUM_REVIEWS 10

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char director[MAX_DIRECTOR_LENGTH];
    char cast[MAX_CAST_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    int rating;
    char reviews[MAX_NUM_REVIEWS][MAX_REVIEW_LENGTH];
    int num_reviews;
} Movie;

void print_movie(Movie* movie) {
    printf("Title: %s\n", movie->title);
    printf("Director: %s\n", movie->director);
    printf("Cast: %s\n", movie->cast);
    printf("Genre: %s\n", movie->genre);
    printf("Rating: %d\n", movie->rating);
    printf("Reviews:\n");
    for (int i = 0; i < movie->num_reviews; i++) {
        printf("%d. %s\n", i+1, movie->reviews[i]);
    }
}

void add_review(Movie* movie, char* review) {
    if (movie->num_reviews >= MAX_NUM_REVIEWS) {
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
    strcpy(movie.cast, "Tim Robbins, Morgan Freeman, Bob Gunton");
    strcpy(movie.genre, "Drama");
    movie.rating = 4;
    add_review(&movie, "One of the best movies I've ever seen!");
    add_review(&movie, "A masterpiece of storytelling.");
    print_movie(&movie);
    return 0;
}