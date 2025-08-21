//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOVIE_NAME_LENGTH 100
#define MAX_MOVIE_RATING_LENGTH 20
#define MAX_MOVIE_REVIEW_LENGTH 200

typedef struct movie {
    char name[MAX_MOVIE_NAME_LENGTH];
    char rating[MAX_MOVIE_RATING_LENGTH];
    char review[MAX_MOVIE_REVIEW_LENGTH];
    int rating_score;
} Movie;

void print_movie(Movie *movie) {
    printf("Movie Name: %s\n", movie->name);
    printf("Movie Rating: %s\n", movie->rating);
    printf("Movie Review: %s\n", movie->review);
    printf("Movie Rating Score: %d\n\n", movie->rating_score);
}

int main() {
    Movie movie1 = {
       .name = "The Shawshank Redemption",
       .rating = "10/10",
       .review = "A must-watch movie with a great storyline and amazing performances by the cast.",
       .rating_score = 10
    };

    Movie movie2 = {
       .name = "The Godfather",
       .rating = "9.5/10",
       .review = "A classic masterpiece with brilliant direction and outstanding performances.",
       .rating_score = 9.5
    };

    Movie movie3 = {
       .name = "The Dark Knight",
       .rating = "9/10",
       .review = "A thrilling movie with an excellent performance by Heath Ledger as the Joker.",
       .rating_score = 9
    };

    Movie *movies[] = {&movie1, &movie2, &movie3};
    int num_movies = sizeof(movies) / sizeof(movies[0]);

    printf("Movie Ratings:\n");
    for (int i = 0; i < num_movies; i++) {
        print_movie(movies[i]);
    }

    return 0;
}