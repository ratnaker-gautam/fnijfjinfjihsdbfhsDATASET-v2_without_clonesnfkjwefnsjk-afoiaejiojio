//Code Llama-13B DATASET v1.0 Category: Movie Rating System ; Style: shape shifting
/*
 * Movie Rating System Example Program
 *
 * This program uses a shape shifting approach to rate movies.
 * The rating system is based on the movie's genre and runtime.
 */

#include <stdio.h>

// Define the rating system
#define RATING_GENRE_ACTION 1
#define RATING_GENRE_ADVENTURE 2
#define RATING_GENRE_COMEDY 3
#define RATING_RUNTIME_SHORT 1
#define RATING_RUNTIME_LONG 2

// Define the movies
struct Movie {
    char *name;
    int genre;
    int runtime;
};

// Define the rating function
int rate_movie(struct Movie *movie) {
    if (movie->genre == RATING_GENRE_ACTION) {
        if (movie->runtime <= RATING_RUNTIME_SHORT) {
            return 1;
        } else if (movie->runtime <= RATING_RUNTIME_LONG) {
            return 2;
        } else {
            return 3;
        }
    } else if (movie->genre == RATING_GENRE_ADVENTURE) {
        if (movie->runtime <= RATING_RUNTIME_SHORT) {
            return 2;
        } else if (movie->runtime <= RATING_RUNTIME_LONG) {
            return 3;
        } else {
            return 4;
        }
    } else if (movie->genre == RATING_GENRE_COMEDY) {
        if (movie->runtime <= RATING_RUNTIME_SHORT) {
            return 3;
        } else if (movie->runtime <= RATING_RUNTIME_LONG) {
            return 4;
        } else {
            return 5;
        }
    } else {
        return 0;
    }
}

int main() {
    struct Movie movies[3] = {
        {"The Matrix", RATING_GENRE_ACTION, 120},
        {"Jurassic Park", RATING_GENRE_ADVENTURE, 120},
        {"The Hangover", RATING_GENRE_COMEDY, 100}
    };

    for (int i = 0; i < 3; i++) {
        printf("Movie: %s\n", movies[i].name);
        printf("Genre: %d\n", movies[i].genre);
        printf("Runtime: %d\n", movies[i].runtime);
        printf("Rating: %d\n", rate_movie(&movies[i]));
        printf("\n");
    }

    return 0;
}