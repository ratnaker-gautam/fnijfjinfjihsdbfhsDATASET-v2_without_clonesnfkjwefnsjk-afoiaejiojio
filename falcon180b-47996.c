//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_MOVIES 10
#define NUM_RATERS 5
#define NUM_RATINGS 3
#define MIN_RATING 1
#define MAX_RATING 5

typedef struct {
    int id;
    char title[100];
    int num_ratings;
    int total_rating;
    double average_rating;
    int rating_counts[MAX_RATING - MIN_RATING + 1];
} Movie;

void initialize_ratings(Movie* movies, int num_movies) {
    for (int i = 0; i < num_movies; i++) {
        movies[i].num_ratings = 0;
        movies[i].total_rating = 0;
        for (int j = 0; j < MAX_RATING - MIN_RATING + 1; j++) {
            movies[i].rating_counts[j] = 0;
        }
    }
}

void add_rating(Movie* movies, int movie_id, int rater_id, int rating) {
    movies[movie_id].num_ratings++;
    movies[movie_id].total_rating += rating;
    movies[movie_id].rating_counts[rating - MIN_RATING]++;
}

void print_movies(Movie* movies, int num_movies) {
    for (int i = 0; i < num_movies; i++) {
        printf("ID: %d\nTitle: %s\nNum Ratings: %d\nTotal Rating: %d\nAverage Rating: %.2f\n",
               movies[i].id, movies[i].title, movies[i].num_ratings, movies[i].total_rating, movies[i].average_rating);
        for (int j = 0; j < MAX_RATING - MIN_RATING + 1; j++) {
            printf("Rating %d: %d (%.2f%%)\n", j + MIN_RATING, movies[i].rating_counts[j], 100.0 * movies[i].rating_counts[j] / movies[i].num_ratings);
        }
        printf("\n");
    }
}

int main() {
    // Initialize movies
    Movie movies[NUM_MOVIES];
    initialize_ratings(movies, NUM_MOVIES);

    // Add ratings
    add_rating(movies, 0, 0, 5);
    add_rating(movies, 0, 1, 4);
    add_rating(movies, 0, 2, 3);
    add_rating(movies, 0, 3, 4);
    add_rating(movies, 0, 4, 5);

    add_rating(movies, 1, 0, 3);
    add_rating(movies, 1, 1, 4);
    add_rating(movies, 1, 2, 5);
    add_rating(movies, 1, 3, 4);
    add_rating(movies, 1, 4, 5);

    add_rating(movies, 2, 0, 3);
    add_rating(movies, 2, 1, 4);
    add_rating(movies, 2, 2, 5);
    add_rating(movies, 2, 3, 4);
    add_rating(movies, 2, 4, 5);

    // Print movies
    print_movies(movies, NUM_MOVIES);

    return 0;
}