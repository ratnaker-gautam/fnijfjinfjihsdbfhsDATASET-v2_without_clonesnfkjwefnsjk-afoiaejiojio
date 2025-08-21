//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 5

typedef struct {
    char title[50];
    int ratings[MAX_RATINGS];
    int num_ratings;
} Movie;

void generate_random_ratings(Movie *movie) {
    srand(time(NULL));
    for (int i = 0; i < MAX_RATINGS; i++) {
        movie->ratings[i] = rand() % 5 + 1;
    }
    movie->num_ratings = MAX_RATINGS;
}

void print_movie_info(Movie *movie) {
    printf("Title: %s\n", movie->title);
    printf("Ratings:");
    for (int i = 0; i < movie->num_ratings; i++) {
        printf(" %d", movie->ratings[i]);
    }
    printf("\n");
}

int main() {
    Movie movies[MAX_MOVIES];

    // Generate random ratings for each movie
    for (int i = 0; i < MAX_MOVIES; i++) {
        generate_random_ratings(&movies[i]);
    }

    // Sort movies by ratings
    for (int i = 0; i < MAX_MOVIES - 1; i++) {
        for (int j = i + 1; j < MAX_MOVIES; j++) {
            if (movies[i].num_ratings > movies[j].num_ratings) {
                Movie temp = movies[i];
                movies[i] = movies[j];
                movies[j] = temp;
            } else if (movies[i].num_ratings == movies[j].num_ratings) {
                if (movies[i].ratings[0] > movies[j].ratings[0]) {
                    Movie temp = movies[i];
                    movies[i] = movies[j];
                    movies[j] = temp;
                }
            }
        }
    }

    // Print top 10 movies
    printf("Top 10 Movies:\n");
    for (int i = 0; i < 10; i++) {
        print_movie_info(&movies[i]);
    }

    return 0;
}