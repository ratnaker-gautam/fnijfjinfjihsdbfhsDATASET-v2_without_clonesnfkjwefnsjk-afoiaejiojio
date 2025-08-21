//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_RATINGS 5

// Struct to hold movie details and ratings
typedef struct {
    char title[50];
    int ratings[MAX_RATINGS];
    int num_ratings;
} Movie;

// Function to initialize a movie with default ratings
void init_movie(Movie *movie) {
    strcpy(movie->title, "N/A");
    for (int i = 0; i < MAX_RATINGS; i++) {
        movie->ratings[i] = 0;
    }
    movie->num_ratings = 0;
}

// Function to add a rating to a movie
void rate_movie(Movie *movie, int rating) {
    movie->ratings[movie->num_ratings] = rating;
    movie->num_ratings++;
}

// Function to print a movie's details and ratings
void print_movie(Movie *movie) {
    printf("Title: %s\n", movie->title);
    printf("Ratings:\n");
    for (int i = 0; i < movie->num_ratings; i++) {
        printf("%d\n", movie->ratings[i]);
    }
}

// Function to calculate the average rating of a movie
double avg_rating(Movie *movie) {
    int sum = 0;
    for (int i = 0; i < movie->num_ratings; i++) {
        sum += movie->ratings[i];
    }
    return (double) sum / movie->num_ratings;
}

// Main function to demonstrate usage of the movie rating system
int main() {
    Movie movie1;
    init_movie(&movie1);

    rate_movie(&movie1, 5);
    rate_movie(&movie1, 4);
    rate_movie(&movie1, 3);

    print_movie(&movie1);

    double avg_rating1 = avg_rating(&movie1);
    printf("Average rating for movie 1: %.2f\n", avg_rating1);

    Movie movie2;
    init_movie(&movie2);

    rate_movie(&movie2, 4);
    rate_movie(&movie2, 4);
    rate_movie(&movie2, 4);
    rate_movie(&movie2, 5);

    print_movie(&movie2);

    double avg_rating2 = avg_rating(&movie2);
    printf("Average rating for movie 2: %.2f\n", avg_rating2);

    return 0;
}