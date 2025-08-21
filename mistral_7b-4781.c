//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MOVIES 1000
#define MAX_RATINGS 10
#define MAX_CHARS 100

typedef struct {
    char title[MAX_CHARS];
    char director[MAX_CHARS];
    int year;
    float rating[MAX_RATINGS];
    int numRatings;
} Movie;

void initializeMovie(Movie* movie) {
    memset(movie->title, '\0', MAX_CHARS);
    memset(movie->director, '\0', MAX_CHARS);
    movie->year = 0;
    for (int i = 0; i < MAX_RATINGS; i++) {
        movie->rating[i] = 0.0;
    }
    movie->numRatings = 0;
}

void printMovie(Movie movie) {
    printf("%s (%d) - %s - ", movie.title, movie.year, movie.director);
    for (int i = 0; i < movie.numRatings; i++) {
        printf("%.1f ", movie.rating[i]);
    }
    printf("\n");
}

void addRating(Movie* movie, float rating) {
    movie->rating[movie->numRatings] = rating;
    movie->numRatings++;
}

int main() {
    Movie movies[MAX_MOVIES];
    int numMovies = 0;

    srand(time(NULL));

    while (numMovies < 10) {
        Movie movie;
        initializeMovie(&movie);

        printf("Enter movie title: ");
        scanf("%s", movie.title);

        printf("Enter movie director: ");
        scanf("%s", movie.director);

        movie.year = rand() % (2022 - 1900 + 1) + 1900;

        printf("Enter movie ratings (up to %d):\n", MAX_RATINGS);
        for (int i = 0; i < MAX_RATINGS; i++) {
            float rating;
            scanf("%f", &rating);
            if (rating >= 0 && rating <= 10) {
                addRating(&movie, rating);
            } else {
                printf("Invalid rating, please enter a number between 0 and 10.\n");
                i--;
            }
        }

        printf("\n");

        printf("Movie added: %s (%d) - %s - ", movie.title, movie.year, movie.director);
        for (int i = 0; i < movie.numRatings; i++) {
            printf("%.1f ", movie.rating[i]);
        }
        printf("\n");

        movies[numMovies] = movie;
        numMovies++;
    }

    printf("\n");

    printf("Listing movies:\n");
    for (int i = 0; i < numMovies; i++) {
        printMovie(movies[i]);
    }

    return 0;
}