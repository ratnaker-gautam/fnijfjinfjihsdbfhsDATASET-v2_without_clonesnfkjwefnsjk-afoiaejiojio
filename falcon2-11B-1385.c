//Falcon2-11B DATASET v1.0 Category: Movie Rating System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* title;
    int num_ratings;
    float average_rating;
} Movie;

Movie* createMovie(char* title, int num_ratings, float average_rating) {
    Movie* movie = (Movie*) malloc(sizeof(Movie));
    if (movie == NULL) {
        perror("malloc");
        return NULL;
    }
    movie->title = strdup(title);
    movie->num_ratings = num_ratings;
    movie->average_rating = average_rating;
    return movie;
}

void destroyMovie(Movie* movie) {
    if (movie!= NULL) {
        free(movie->title);
        free(movie);
    }
}

void printMovie(Movie* movie) {
    if (movie!= NULL) {
        printf("%s - %d ratings - %.2f average rating\n", movie->title, movie->num_ratings, movie->average_rating);
    }
}

int main() {
    Movie* movie1 = createMovie("Inception", 5, 8.5);
    Movie* movie2 = createMovie("The Dark Knight", 3, 9.0);
    Movie* movie3 = createMovie("The Shawshank Redemption", 10, 9.3);

    printMovie(movie1);
    printMovie(movie2);
    printMovie(movie3);

    destroyMovie(movie1);
    destroyMovie(movie2);
    destroyMovie(movie3);

    return 0;
}