//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define TITLE_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    float rating;
} Movie;

Movie movieList[MAX_MOVIES];
int movieCount = 0;

void displayMenu();
void addMovie();
void displayMovies();
void sortMovies();
void findMovie();
int riddle();

int main() {
    if (riddle() == 1) {
        int choice;
        while (1) {
            displayMenu();
            scanf("%d", &choice);
            switch (choice) {
                case 1:
                    addMovie();
                    break;
                case 2:
                    displayMovies();
                    break;
                case 3:
                    sortMovies();
                    break;
                case 4:
                    findMovie();
                    break;
                case 0:
                    printf("Exiting the Movie Rating System. Farewell!\n");
                    return 0;
                default:
                    printf("Invalid choice! Please select again.\n");
            }
        }
    } else {
        printf("Riddle unsolved! Access denied.\n");
    }
    return 0;
}

void displayMenu() {
    printf("\n--- Movie Rating System ---\n");
    printf("1. Add Movie\n");
    printf("2. Display Movies\n");
    printf("3. Sort Movies by Rating\n");
    printf("4. Find Movie by Title\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

void addMovie() {
    if (movieCount >= MAX_MOVIES) {
        printf("Movie list is full! Cannot add more movies.\n");
        return;
    }
    printf("Enter movie title: ");
    getchar(); // Clear newline from previous input
    fgets(movieList[movieCount].title, TITLE_LENGTH, stdin);
    movieList[movieCount].title[strcspn(movieList[movieCount].title, "\n")] = 0; // Remove newline char

    printf("Enter movie rating (0.0 to 10.0): ");
    scanf("%f", &movieList[movieCount].rating);
    if (movieList[movieCount].rating < 0.0 || movieList[movieCount].rating > 10.0) {
        printf("Invalid rating! Please enter a value between 0.0 and 10.0.\n");
        movieList[movieCount].rating = 0.0;
    }
    movieCount++;
    printf("Movie added successfully!\n");
}

void displayMovies() {
    if (movieCount == 0) {
        printf("No movies to display.\n");
        return;
    }
    printf("\n--- List of Movies ---\n");
    for (int i = 0; i < movieCount; i++) {
        printf("%d. %s - Rating: %.1f\n", i + 1, movieList[i].title, movieList[i].rating);
    }
}

void sortMovies() {
    for (int i = 0; i < movieCount - 1; i++) {
        for (int j = i + 1; j < movieCount; j++) {
            if (movieList[i].rating < movieList[j].rating) {
                Movie temp = movieList[i];
                movieList[i] = movieList[j];
                movieList[j] = temp;
            }
        }
    }
    printf("Movies sorted by rating in descending order!\n");
}

void findMovie() {
    char searchTitle[TITLE_LENGTH];
    printf("Enter the title of the movie to find: ");
    getchar(); // Clear newline
    fgets(searchTitle, TITLE_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline char

    for (int i = 0; i < movieCount; i++) {
        if (strcmp(movieList[i].title, searchTitle) == 0) {
            printf("Found: %s - Rating: %.1f\n", movieList[i].title, movieList[i].rating);
            return;
        }
    }
    printf("Movie not found in the list.\n");
}

int riddle() {
    char answer[100];
    printf("To access the movie rating system, solve the riddle:\n");
    printf("I speak without a mouth and hear without ears. I have no body, but I come alive with the wind. What am I?\n");
    printf("Your answer: ");
    getchar(); // Clear newline
    fgets(answer, 100, stdin);
    answer[strcspn(answer, "\n")] = 0; // Remove newline char

    if (strcmp(answer, "echo") == 0) {
        printf("Correct! Access granted.\n");
        return 1;
    }
    return 0;
}