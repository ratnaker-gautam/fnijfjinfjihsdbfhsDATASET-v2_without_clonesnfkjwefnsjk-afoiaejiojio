//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 10
#define MAX_USERS 5
#define NAME_LENGTH 50

typedef struct {
    char title[NAME_LENGTH];
    int ratings[MAX_USERS];
    int totalRatings;
    float averageRating;
} Movie;

typedef struct {
    char name[NAME_LENGTH];
    int id;
} User;

void initializeMovies(Movie movies[], int count);
void initializeUsers(User users[], int count);
void rateMovie(Movie *movie, User *user);
void calculateAverageRating(Movie *movie);
void displayMovies(Movie movies[], int movieCount);
void displayUserRatings(Movie movies[], int movieCount, User user);

int main() {
    Movie movies[MAX_MOVIES];
    User users[MAX_USERS];
    int movieCount = MAX_MOVIES;
    int userCount = MAX_USERS;

    initializeMovies(movies, movieCount);
    initializeUsers(users, userCount);

    int option, movieIndex, userIndex;

    while (1) {
        printf("\nWelcome to the Movie Rating System\n");
        printf("1. Rate a movie\n");
        printf("2. Display all movies\n");
        printf("3. Display user ratings\n");
        printf("4. Exit\n");
        printf("Enter your option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Select a user (0 to %d): ", userCount - 1);
                scanf("%d", &userIndex);
                if (userIndex < 0 || userIndex >= userCount) {
                    printf("Invalid user index!\n");
                    break;
                }
                
                printf("Select a movie (0 to %d): ", movieCount - 1);
                scanf("%d", &movieIndex);
                if (movieIndex < 0 || movieIndex >= movieCount) {
                    printf("Invalid movie index!\n");
                    break;
                }

                rateMovie(&movies[movieIndex], &users[userIndex]);
                break;

            case 2:
                displayMovies(movies, movieCount);
                break;

            case 3:
                printf("Select a user (0 to %d): ", userCount - 1);
                scanf("%d", &userIndex);
                if (userIndex < 0 || userIndex >= userCount) {
                    printf("Invalid user index!\n");
                    break;
                }
                
                displayUserRatings(movies, movieCount, users[userIndex]);
                break;

            case 4:
                printf("Exiting the program.\n");
                exit(0);

            default:
                printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}

void initializeMovies(Movie movies[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(movies[i].title, NAME_LENGTH, "Movie %d", i + 1);
        memset(movies[i].ratings, -1, sizeof(movies[i].ratings)); // Initialize ratings to -1 (unrated)
        movies[i].totalRatings = 0;
        movies[i].averageRating = 0.0;
    }
}

void initializeUsers(User users[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(users[i].name, NAME_LENGTH, "User %d", i + 1);
        users[i].id = i;
    }
}

void rateMovie(Movie *movie, User *user) {
    int rating;
    printf("Rate '%s' (0 to 5): ", movie->title);
    scanf("%d", &rating);
    
    if (rating < 0 || rating > 5) {
        printf("Invalid rating! Please rate between 0 to 5.\n");
        return;
    }

    if (movie->ratings[user->id] != -1) {
        printf("You have already rated this movie! Your previous rating was %d.\n", movie->ratings[user->id]);
    }

    movie->ratings[user->id] = rating;
    movie->totalRatings++;
    calculateAverageRating(movie);
    printf("Thank you for rating '%s'!\n", movie->title);
}

void calculateAverageRating(Movie *movie) {
    int sum = 0;
    int count = 0;
    for (int i = 0; i < MAX_USERS; i++) {
        if (movie->ratings[i] != -1) {
            sum += movie->ratings[i];
            count++;
        }
    }
    movie->averageRating = (count > 0) ? (float)sum / count : 0.0f;
}

void displayMovies(Movie movies[], int movieCount) {
    printf("\nMovies Ratings:\n");
    for (int i = 0; i < movieCount; i++) {
        printf("Title: %s, Average Rating: %.2f\n", movies[i].title, movies[i].averageRating);
    }
}

void displayUserRatings(Movie movies[], int movieCount, User user) {
    printf("\nRatings by %s:\n", user.name);
    for (int i = 0; i < movieCount; i++) {
        if (movies[i].ratings[user.id] != -1) {
            printf("Movie: %s, Your Rating: %d\n", movies[i].title, movies[i].ratings[user.id]);
        } else {
            printf("Movie: %s, Your Rating: Not rated yet.\n", movies[i].title);
        }
    }
}