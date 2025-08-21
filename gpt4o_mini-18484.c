//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_REVIEW_LENGTH 256

typedef struct {
    char title[100];
    char genre[50];
    float rating;
    char reviews[MAX_MOVIES][MAX_REVIEW_LENGTH];
    int reviewCount;
} Movie;

void displayMenu() {
    printf("\n--- Movie Rating System ---\n");
    printf("1. Add a movie\n");
    printf("2. Rate a movie\n");
    printf("3. Add a review\n");
    printf("4. Display movie details\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

void addMovie(Movie *movies, int *movieCount) {
    if (*movieCount >= MAX_MOVIES) {
        printf("Movie list is full!\n");
        return;
    }

    Movie newMovie;
    printf("Enter movie title: ");
    scanf(" %[^\n]", newMovie.title);
    printf("Enter movie genre: ");
    scanf(" %[^\n]", newMovie.genre);
    newMovie.rating = 0.0;
    newMovie.reviewCount = 0;

    movies[*movieCount] = newMovie;
    (*movieCount)++;
    printf("Movie added successfully!\n");
}

void rateMovie(Movie *movies, int movieCount) {
    char title[100];
    float rating;
    printf("Enter movie title to rate: ");
    scanf(" %[^\n]", title);

    for (int i = 0; i < movieCount; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            printf("Enter rating (0 to 5): ");
            scanf("%f", &rating);
            if (rating >= 0 && rating <= 5) {
                movies[i].rating = rating;
                printf("Rating updated!\n");
            } else {
                printf("Invalid rating. It must be between 0 and 5.\n");
            }
            return;
        }
    }
    printf("Movie not found!\n");
}

void addReview(Movie *movies, int movieCount) {
    char title[100];
    char review[MAX_REVIEW_LENGTH];
    printf("Enter movie title to review: ");
    scanf(" %[^\n]", title);

    for (int i = 0; i < movieCount; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            if (movies[i].reviewCount >= MAX_MOVIES) {
                printf("Maximum review limit reached for this movie!\n");
                return;
            }
            printf("Enter your review: ");
            scanf(" %[^\n]", review);
            strcpy(movies[i].reviews[movies[i].reviewCount], review);
            movies[i].reviewCount++;
            printf("Review added successfully!\n");
            return;
        }
    }
    printf("Movie not found!\n");
}

void displayMovies(Movie *movies, int movieCount) {
    if (movieCount == 0) {
        printf("No movies available.\n");
        return;
    }

    for (int i = 0; i < movieCount; i++) {
        printf("\nTitle: %s\n", movies[i].title);
        printf("Genre: %s\n", movies[i].genre);
        printf("Rating: %.2f\n", movies[i].rating);
        printf("Reviews:\n");
        for (int j = 0; j < movies[i].reviewCount; j++) {
            printf(" - %s\n", movies[i].reviews[j]);
        }
    }
}

int main() {
    Movie movies[MAX_MOVIES];
    int movieCount = 0;
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMovie(movies, &movieCount);
                break;
            case 2:
                rateMovie(movies, movieCount);
                break;
            case 3:
                addReview(movies, movieCount);
                break;
            case 4:
                displayMovies(movies, movieCount);
                break;
            case 5:
                printf("Exiting the Movie Rating System. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
                break;
        }
    }

    return 0;
}