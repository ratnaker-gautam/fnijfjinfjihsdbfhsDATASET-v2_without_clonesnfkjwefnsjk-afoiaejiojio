//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define NUM_RATINGS 100
#define NUM_CATEGORIES 5
#define MIN_RATING 0
#define MAX_RATING 10

typedef struct {
    char category[NUM_CATEGORIES][10];
    int rating[NUM_RATINGS];
} Movie;

void initialize_movies(Movie *movies) {
    int i, j;
    for (i = 0; i < NUM_RATINGS; i++) {
        movies[0].rating[i] = MIN_RATING;
    }
    for (i = 0; i < NUM_CATEGORIES; i++) {
        strcpy(movies[0].category[i], "Action");
    }
}

void print_movie_info(Movie movie) {
    int i;
    printf("Movie Categories:\n");
    for (i = 0; i < NUM_CATEGORIES; i++) {
        printf("%s:\t", movie.category[i]);
    }
    printf("\n");
    printf("Ratings:\n");
    for (i = 0; i < NUM_RATINGS; i++) {
        printf("%d\t", movie.rating[i]);
    }
    printf("\n");
}

void update_rating(Movie *movie, int category_index, int new_rating) {
    if (new_rating > MAX_RATING || new_rating < MIN_RATING) {
        printf("Invalid rating!\n");
        return;
    }
    movie->rating[category_index] = new_rating;
}

void calculate_average_rating(Movie movie) {
    float sum = 0;
    int i;
    for (i = 0; i < NUM_RATINGS; i++) {
        sum += movie.rating[i];
    }
    printf("Average Rating: %.2f\n", sum / NUM_RATINGS);
}

void shannon_entropy(Movie movie) {
    int i, total_ratings = 0;
    float p[NUM_RATINGS][NUM_RATINGS];

    for (i = 0; i < NUM_RATINGS; i++) {
        total_ratings += movie.rating[i];
    }

    for (i = 0; i < NUM_RATINGS; i++) {
        p[i][i] = (float) movie.rating[i] / total_ratings;
    }

    float entropy = 0;
    for (i = 0; i < NUM_RATINGS; i++) {
        entropy -= p[i][i] * log2(p[i][i]);
    }

    printf("Shannon Entropy: %.2f\n", entropy);
}

int main() {
    Movie movie;
    initialize_movies(&movie);

    int i;
    for (i = 0; i < NUM_RATINGS; i++) {
        update_rating(&movie, i, rand() % (MAX_RATING - MIN_RATING + 1) + MIN_RATING);
    }

    print_movie_info(movie);
    calculate_average_rating(movie);
    shannon_entropy(movie);

    return 0;
}