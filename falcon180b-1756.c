//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 1000

typedef struct {
    char title[50];
    int year;
    float rating;
    int num_ratings;
} Movie;

void add_movie(Movie* movies, int num_movies, char* title, int year, float initial_rating) {
    int i;
    for (i = 0; i < num_movies; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            movies[i].year = year;
            movies[i].rating = initial_rating;
            movies[i].num_ratings = 1;
            return;
        }
    }
    if (num_movies >= MAX_MOVIES) {
        printf("Error: Maximum number of movies reached.\n");
        exit(1);
    }
    strcpy(movies[num_movies].title, title);
    movies[num_movies].year = year;
    movies[num_movies].rating = initial_rating;
    movies[num_movies].num_ratings = 1;
    num_movies++;
}

void print_movies(Movie* movies, int num_movies) {
    int i;
    for (i = 0; i < num_movies; i++) {
        printf("%s (%d) - Rating: %.2f (%d ratings)\n", movies[i].title, movies[i].year, movies[i].rating, movies[i].num_ratings);
    }
}

void add_rating(Movie* movies, int num_movies, char* title, float rating) {
    int i;
    for (i = 0; i < num_movies; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            movies[i].rating += rating;
            movies[i].num_ratings++;
            return;
        }
    }
    printf("Error: Movie not found.\n");
}

void main() {
    int num_movies = 0;
    Movie movies[MAX_MOVIES];

    add_movie(movies, num_movies, "The Godfather", 1972, 9.2);
    add_movie(movies, num_movies, "The Shawshank Redemption", 1994, 9.3);
    add_movie(movies, num_movies, "The Dark Knight", 2008, 9.0);

    print_movies(movies, num_movies);

    add_rating(movies, num_movies, "The Godfather", 9.5);
    add_rating(movies, num_movies, "The Shawshank Redemption", 9.7);
    add_rating(movies, num_movies, "The Dark Knight", 8.5);

    print_movies(movies, num_movies);
}