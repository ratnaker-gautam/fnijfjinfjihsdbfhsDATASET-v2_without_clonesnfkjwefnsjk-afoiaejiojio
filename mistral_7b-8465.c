//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATING 10

typedef struct {
    char title[50];
    int rating;
} Movie;

void inputMovie(Movie movies[], int *numMovies) {
    char title[50];
    int rating;

    printf("Enter movie title: ");
    scanf("%s", title);
    strcpy(movies[*numMovies].title, title);

    printf("Enter movie rating (1-10): ");
    scanf("%d", &rating);
    movies[*numMovies].rating = rating;

    (*numMovies)++;
}

void printMovie(Movie movie) {
    printf("%s - %d\n", movie.title, movie.rating);
}

void printMovies(Movie movies[], int numMovies) {
    for (int i = 0; i < numMovies; i++) {
        printMovie(movies[i]);
    }
}

int main() {
    Movie movies[MAX_MOVIES];
    int numMovies = 0;

    while (numMovies < MAX_MOVIES && (numMovies % 5) != 0) {
        inputMovie(movies, &numMovies);
    }

    printf("Movies with %d or more ratings:\n", (numMovies / 5) * 5);
    printMovies(movies, numMovies);

    return 0;
}