//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char title[MAX_NAME_LENGTH];
    float ratings[MAX_MOVIES];
    int ratingCount;
} Movie;

void addMovie(Movie *movie, const char *title) {
    strncpy(movie->title, title, MAX_NAME_LENGTH);
    movie->ratingCount = 0;
}

void rateMovie(Movie *movie, float rating) {
    if (movie->ratingCount < MAX_MOVIES) {
        movie->ratings[movie->ratingCount] = rating;
        movie->ratingCount++;
    } else {
        printf("Alas, the ratings for %s are full!\n", movie->title);
    }
}

float calculateAverageRating(Movie *movie) {
    float sum = 0.0;
    for (int i = 0; i < movie->ratingCount; i++) {
        sum += movie->ratings[i];
    }
    return movie->ratingCount > 0 ? sum / movie->ratingCount : 0.0;
}

void displayMovieRatings(Movie *movie) {
    printf("Forsooth! The ratings for \"%s\":\n", movie->title);
    if (movie->ratingCount == 0) {
        printf("No ratings received as yet.\n");
    } else {
        for (int i = 0; i < movie->ratingCount; i++) {
            printf("Rating %d: %.1f\n", i + 1, movie->ratings[i]);
        }
        printf("Average Rating: %.1f\n", calculateAverageRating(movie));
    }
}

void ratingSystem() {
    Movie movies[MAX_MOVIES];
    int movieCount = 0;
    char title[MAX_NAME_LENGTH];
    float rating;
    int choice;

    printf("Enter the titles of movies to rate, and press 0 to exit.\n");

    while (1) {
        printf("Enter movie title (or 'exit' to stop): ");
        fgets(title, sizeof(title), stdin);
        title[strcspn(title, "\n")] = 0; // Remove newline character

        if (strcmp(title, "exit") == 0) {
            break;
        }

        if (movieCount < MAX_MOVIES) {
            addMovie(&movies[movieCount], title);
            movieCount++;
        } else {
            printf("Limit of movies reached, love doth betray us!\n");
            break;
        }

        printf("Rate the movie (0.0 - 5.0): ");
        scanf("%f", &rating);
        getchar(); // Clear newline from buffer

        if (rating < 0.0 || rating > 5.0) {
            printf("This rating is not worthy, be gone foul number!\n");
        } else {
            rateMovie(&movies[movieCount - 1], rating);
        }

        displayMovieRatings(&movies[movieCount - 1]);
    }

    printf("Thou hast exited the realm of movie ratings, adieu!\n");
}

int main() {
    printf("Welcome to the Shakespearean Movie Rating System!\n");
    ratingSystem();
    return 0;
}