//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE 100
#define MAX_GENRE 50
#define MAX_REVIEW 500

typedef struct {
    char title[MAX_TITLE];
    char genre[MAX_GENRE];
    int year;
    float rating;   // A rating range from 0.0 to 10.0
    char review[MAX_REVIEW];
} Movie;

void displayMovie(const Movie *movie) {
    printf("=========================================\n");
    printf("Title: %s\n", movie->title);
    printf("Genre: %s\n", movie->genre);
    printf("Year: %d\n", movie->year);
    printf("Rating: %.1f/10\n", movie->rating);
    printf("Review: %s\n", movie->review);
    printf("=========================================\n\n");
}

void listMovies(const Movie movies[], int movieCount) {
    printf("=== Movie List ===\n");
    for (int i = 0; i < movieCount; i++) {
        printf("%d. %s (%.1f)\n", i + 1, movies[i].title, movies[i].rating);
    }
    printf("===================\n");
}

void addMovie(Movie movies[], int *movieCount) {
    if (*movieCount >= MAX_MOVIES) {
        printf("Movie list is full!\n");
        return;
    }

    Movie newMovie;
    printf("Enter movie title: ");
    getchar();  // Clear previous input
    fgets(newMovie.title, MAX_TITLE, stdin);
    newMovie.title[strcspn(newMovie.title, "\n")] = 0; // Remove newline

    printf("Enter movie genre: ");
    fgets(newMovie.genre, MAX_GENRE, stdin);
    newMovie.genre[strcspn(newMovie.genre, "\n")] = 0; // Remove newline

    printf("Enter release year: ");
    scanf("%d", &newMovie.year);

    printf("Enter your rating (0.0 - 10.0): ");
    scanf("%f", &newMovie.rating);
    
    printf("Enter your review: ");
    getchar();  // Clear input buffer
    fgets(newMovie.review, MAX_REVIEW, stdin);
    newMovie.review[strcspn(newMovie.review, "\n")] = 0; // Remove newline

    movies[*movieCount] = newMovie;
    (*movieCount)++;
    printf("Movie added successfully!\n\n");
}

void deleteMovie(Movie movies[], int *movieCount) {
    int index;
    listMovies(movies, *movieCount);
    printf("Enter the movie number to delete: ");
    scanf("%d", &index);
    
    if (index < 1 || index > *movieCount) {
        printf("Invalid movie number!\n\n");
        return;
    }

    // Shift movies to remove the selected one
    for (int i = index - 1; i < *movieCount - 1; i++) {
        movies[i] = movies[i + 1];
    }
    (*movieCount)--;
    printf("Movie deleted successfully!\n\n");
}

void findMovie(const Movie movies[], int movieCount) {
    char search[MAX_TITLE];
    printf("Enter movie title to search: ");
    getchar();  // Clear previous input
    fgets(search, MAX_TITLE, stdin);
    search[strcspn(search, "\n")] = 0; // Remove newline

    int found = 0;
    for (int i = 0; i < movieCount; i++) {
        if (strcasestr(movies[i].title, search) != NULL) {
            displayMovie(&movies[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No movies found with the title: %s\n\n", search);
    }
}

int main() {
    Movie movies[MAX_MOVIES];
    int movieCount = 0;
    int choice;

    do {
        printf("=== Movie Rating System ===\n");
        printf("1. Add Movie\n");
        printf("2. List Movies\n");
        printf("3. Delete Movie\n");
        printf("4. Find Movie\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMovie(movies, &movieCount);
                break;
            case 2:
                listMovies(movies, movieCount);
                break;
            case 3:
                deleteMovie(movies, &movieCount);
                break;
            case 4:
                findMovie(movies, movieCount);
                break;
            case 5:
                printf("Exiting the program. Until next time, cinephile!\n");
                break;
            default:
                printf("Invalid selection. Please try again.\n\n");
        }
    } while (choice != 5);

    return 0;
}