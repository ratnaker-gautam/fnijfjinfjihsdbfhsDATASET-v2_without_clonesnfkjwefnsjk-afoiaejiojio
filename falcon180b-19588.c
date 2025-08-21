//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 10
#define MAX_RATING_VALUE 5

struct movie {
    char title[50];
    int ratings[MAX_RATINGS];
    int total_rating;
    int rating_count;
};

int main() {
    int num_movies, num_ratings;
    struct movie movies[MAX_MOVIES];
    char movie_title[50];
    int rating_value;

    printf("Welcome to the C Movie Rating System!\n");

    // Initialize all movies with zero ratings and rating counts
    for (int i = 0; i < MAX_MOVIES; i++) {
        movies[i].total_rating = 0;
        movies[i].rating_count = 0;
        strcpy(movies[i].title, "");
    }

    printf("How many movies do you want to rate? ");
    scanf("%d", &num_movies);

    for (int i = 0; i < num_movies; i++) {
        printf("Enter movie title %d: ", i+1);
        scanf("%s", movie_title);
        strcpy(movies[i].title, movie_title);
    }

    printf("How many ratings do you want to give? ");
    scanf("%d", &num_ratings);

    for (int i = 0; i < num_movies; i++) {
        for (int j = 0; j < num_ratings; j++) {
            printf("Enter rating for %s (0-5): ", movies[i].title);
            scanf("%d", &rating_value);
            movies[i].ratings[j] = rating_value;
            movies[i].total_rating += rating_value;
            movies[i].rating_count++;
        }
    }

    printf("\nMovie Ratings:\n");
    for (int i = 0; i < num_movies; i++) {
        printf("Movie Title: %s\n", movies[i].title);
        printf("Total Ratings: %d\n", movies[i].rating_count);
        printf("Average Rating: %.2f\n\n", (float)movies[i].total_rating / movies[i].rating_count);
    }

    return 0;
}