//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Function prototypes
void generate_movie_rating(int rating);
void print_movie_rating(int rating);

int main() {
    int rating;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate a random movie rating between 0 and 10
    rating = rand() % 11;

    // Print the movie rating
    printf("Movie Rating: ");
    generate_movie_rating(rating);

    return 0;
}

void generate_movie_rating(int rating) {
    if (rating == 0) {
        printf("Rotten");
    } else if (rating == 1) {
        printf("Rotten");
    } else if (rating == 2) {
        printf("Rotten");
    } else if (rating == 3) {
        printf("Rotten");
    } else if (rating == 4) {
        printf("Rotten");
    } else if (rating == 5) {
        printf("Rotten");
    } else if (rating == 6) {
        printf("Fresh");
    } else if (rating == 7) {
        printf("Fresh");
    } else if (rating == 8) {
        printf("Fresh");
    } else if (rating == 9) {
        printf("Fresh");
    } else if (rating == 10) {
        printf("Fresh");
    }
}

void print_movie_rating(int rating) {
    if (rating == 0) {
        printf("Rotten");
    } else if (rating == 1) {
        printf("Rotten");
    } else if (rating == 2) {
        printf("Rotten");
    } else if (rating == 3) {
        printf("Rotten");
    } else if (rating == 4) {
        printf("Rotten");
    } else if (rating == 5) {
        printf("Rotten");
    } else if (rating == 6) {
        printf("Fresh");
    } else if (rating == 7) {
        printf("Fresh");
    } else if (rating == 8) {
        printf("Fresh");
    } else if (rating == 9) {
        printf("Fresh");
    } else if (rating == 10) {
        printf("Fresh");
    }
}