//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 100

typedef struct {
    char title[100];
    int rating;
} Movie;

void generateRandomMovie(Movie* movie) {
    const char* adjectives[] = {"Super", "Ultra", "Mega", "Hyper", "Cyber", "Neo", "Nano", "Quantum", "Cosmic", "Galactic"};
    const char* nouns[] = {"Adventure", "Romance", "Comedy", "Drama", "Thriller", "Horror", "Sci-Fi", "Fantasy", "Mystery", "Documentary"};

    movie->rating = rand() % 101;

    sprintf(movie->title, "%s %s", adjectives[rand() % 10], nouns[rand() % 10]);
}

void printMovie(const Movie* movie) {
    printf("%s (%d)\n", movie->title, movie->rating);
}

int main() {
    srand(time(NULL));

    Movie movies[MAX_MOVIES];
    int numMovies = 0;

    while (numMovies < MAX_MOVIES) {
        generateRandomMovie(&movies[numMovies]);
        numMovies++;
    }

    int numRatings = 0;
    while (numRatings < MAX_RATINGS) {
        int index = rand() % numMovies;
        movies[index].rating += rand() % 6 - 3;
        numRatings++;
    }

    printf("Movie Ratings:\n");
    for (int i = 0; i < numMovies; i++) {
        printMovie(&movies[i]);
    }

    return 0;
}