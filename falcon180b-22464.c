//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 10

typedef struct {
    char title[50];
    int year;
    float rating;
} Movie;

void generate_movies(Movie movies[]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_MOVIES; i++) {
        strcpy(movies[i].title, "Movie ");
        sprintf(&movies[i].title[7], "%d", i + 1);
        movies[i].year = rand() % 100;
        movies[i].rating = rand() % 101 / 10.0;
    }
}

void print_movies(Movie movies[]) {
    for (int i = 0; i < MAX_MOVIES; i++) {
        printf("%s (%d) - %.1f/10\n", movies[i].title, movies[i].year, movies[i].rating);
    }
}

void sort_movies(Movie movies[]) {
    for (int i = 0; i < MAX_MOVIES - 1; i++) {
        for (int j = 0; j < MAX_MOVIES - i - 1; j++) {
            if (movies[j].rating < movies[j + 1].rating) {
                Movie temp = movies[j];
                movies[j] = movies[j + 1];
                movies[j + 1] = temp;
            }
        }
    }
}

int main() {
    Movie movies[MAX_MOVIES];
    generate_movies(movies);
    printf("Initial list of movies:\n");
    print_movies(movies);
    sort_movies(movies);
    printf("\nSorted list of movies:\n");
    print_movies(movies);
    return 0;
}