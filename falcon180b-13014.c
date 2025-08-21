//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 1000
#define MAX_RATING_VALUE 5

typedef struct {
    char title[50];
    int year;
    char genre[20];
    int rating;
    int rating_count;
} Movie;

void add_movie(Movie *movies, int n, char *title, int year, char *genre, int rating) {
    if (n >= MAX_MOVIES) {
        printf("Error: Maximum number of movies reached.\n");
        return;
    }
    strcpy(movies[n].title, title);
    movies[n].year = year;
    strcpy(movies[n].genre, genre);
    movies[n].rating = rating;
    movies[n].rating_count = 1;
}

void rate_movie(Movie *movies, int n, int rating) {
    if (n >= MAX_MOVIES) {
        printf("Error: Movie not found.\n");
        return;
    }
    movies[n].rating += rating;
    movies[n].rating_count++;
}

void print_movies(Movie *movies, int n) {
    printf("Movie Ratings:\n");
    for (int i = 0; i < n; i++) {
        printf("%s (%d) - %s - %d ratings - %.1f\n", movies[i].title, movies[i].year, movies[i].genre, movies[i].rating_count, (float)movies[i].rating / movies[i].rating_count);
    }
}

int main() {
    Movie movies[MAX_MOVIES];
    int n = 0;

    add_movie(movies, n, "The Notebook", 2004, "Romance", 5);
    add_movie(movies, n, "Titanic", 1997, "Romance", 5);
    add_movie(movies, n, "Sleepless in Seattle", 1993, "Romance", 4);
    add_movie(movies, n, "When Harry Met Sally", 1989, "Romance", 4);
    add_movie(movies, n, "Casablanca", 1942, "Romance", 5);

    printf("Top Rated Romantic Movies:\n");
    print_movies(movies, n);

    return 0;
}