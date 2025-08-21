//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 1000

typedef struct {
    char title[100];
    int year;
    int rating;
    int num_votes;
} Movie;

Movie movies[MAX_MOVIES];
int num_movies = 0;

void add_movie(char* title, int year, int rating) {
    if (num_movies >= MAX_MOVIES) {
        printf("Error: Maximum number of movies reached.\n");
        return;
    }

    strncpy(movies[num_movies].title, title, 99);
    movies[num_movies].year = year;
    movies[num_movies].rating = rating;
    movies[num_movies].num_votes = 0;

    num_movies++;
}

void vote_movie(int index, int rating) {
    if (index < 0 || index >= num_movies) {
        printf("Error: Invalid movie index.\n");
        return;
    }

    movies[index].rating += rating;
    movies[index].num_votes++;
}

void display_movies() {
    printf("Movie Ratings:\n");
    for (int i = 0; i < num_movies; i++) {
        printf("%d. %s (%d) - %d votes - %.2f\n", i+1, movies[i].title, movies[i].year, movies[i].num_votes, (float)movies[i].rating / movies[i].num_votes);
    }
}

int main() {
    add_movie("The Shawshank Redemption", 1994, 9.2);
    add_movie("The Godfather", 1972, 9.1);
    add_movie("The Dark Knight", 2008, 9.0);

    vote_movie(0, 10);
    vote_movie(1, 8);
    vote_movie(2, 7);

    display_movies();

    return 0;
}