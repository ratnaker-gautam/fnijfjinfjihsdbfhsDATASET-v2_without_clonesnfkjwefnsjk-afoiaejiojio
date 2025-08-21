//Code Llama-13B DATASET v1.0 Category: Movie Rating System ; Style: statistical
/*
 * Movie Rating System
 *
 * This program allows users to input their ratings for different movies and
 * stores the ratings in a database. It also calculates the average rating
 * for each movie and provides a summary of the ratings.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATING 5

typedef struct {
    char title[100];
    int rating;
} Movie;

int main() {
    Movie movies[MAX_MOVIES];
    int num_movies = 0;
    int total_ratings = 0;
    int average_rating = 0;

    // Initialize the database
    for (int i = 0; i < MAX_MOVIES; i++) {
        movies[i].rating = 0;
    }

    // Add movies to the database
    while (1) {
        printf("Enter the title of the movie: ");
        scanf("%s", movies[num_movies].title);

        if (strcmp(movies[num_movies].title, "quit") == 0) {
            break;
        }

        printf("Enter the rating (1-5): ");
        scanf("%d", &movies[num_movies].rating);

        num_movies++;
    }

    // Calculate the average rating for each movie
    for (int i = 0; i < num_movies; i++) {
        total_ratings += movies[i].rating;
    }

    average_rating = total_ratings / num_movies;

    // Print the summary of the ratings
    printf("Movie Ratings:\n");
    for (int i = 0; i < num_movies; i++) {
        printf("%s: %d\n", movies[i].title, movies[i].rating);
    }
    printf("Average rating: %d\n", average_rating);

    return 0;
}