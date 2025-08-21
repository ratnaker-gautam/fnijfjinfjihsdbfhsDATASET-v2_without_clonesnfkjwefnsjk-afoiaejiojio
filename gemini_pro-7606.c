//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: unmistakable
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE_LEN 50
#define MAX_RATING_LEN 5

typedef struct {
    char title[MAX_TITLE_LEN];
    char rating[MAX_RATING_LEN];
} Movie;

Movie movies[MAX_MOVIES];
int num_movies = 0;

void add_movie(char *title, char *rating) {
    strcpy(movies[num_movies].title, title);
    strcpy(movies[num_movies].rating, rating);
    num_movies++;
}

void print_movies() {
    for (int i = 0; i < num_movies; i++) {
        printf("%s (%s)\n", movies[i].title, movies[i].rating);
    }
}

void sort_movies_by_rating() {
    for (int i = 0; i < num_movies - 1; i++) {
        for (int j = 0; j < num_movies - i - 1; j++) {
            if (strcmp(movies[j].rating, movies[j + 1].rating) > 0) {
                Movie temp = movies[j];
                movies[j] = movies[j + 1];
                movies[j + 1] = temp;
            }
        }
    }
}

int main() {
    add_movie("The Shawshank Redemption", "PG-13");
    add_movie("The Godfather", "R");
    add_movie("The Dark Knight", "PG-13");
    add_movie("12 Angry Men", "PG");
    add_movie("Schindler's List", "R");

    print_movies();

    sort_movies_by_rating();

    printf("\nSorted movies by rating:\n");
    print_movies();

    return 0;
}