//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE_LENGTH 100
#define MAX_REVIEW_LENGTH 300

typedef struct {
    char title[MAX_TITLE_LENGTH];
    float rating;
    char review[MAX_REVIEW_LENGTH];
} Movie;

void addMovie(Movie movies[], int *count);
void displayMovies(const Movie movies[], int count);
void saveMoviesToFile(const Movie movies[], int count);
void loadMoviesFromFile(Movie movies[], int *count);

int main() {
    Movie movies[MAX_MOVIES];
    int count = 0;
    int choice;

    loadMoviesFromFile(movies, &count);

    do {
        printf("\nMovie Rating System\n");
        printf("1. Add Movie\n");
        printf("2. Display Movies\n");
        printf("3. Save & Exit\n");
        printf("4. Load Movies from File\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMovie(movies, &count);
                break;
            case 2:
                displayMovies(movies, count);
                break;
            case 3:
                saveMoviesToFile(movies, count);
                printf("Movies saved successfully!\n");
                exit(0);
            case 4:
                loadMoviesFromFile(movies, &count);
                printf("Movies loaded successfully!\n");
                break;
            case 0:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void addMovie(Movie movies[], int *count) {
    if (*count >= MAX_MOVIES) {
        printf("Movie limit reached, can't add more movies.\n");
        return;
    }
    
    Movie newMovie;

    printf("Enter movie title: ");
    getchar(); // to consume the newline character left by previous scanf
    fgets(newMovie.title, MAX_TITLE_LENGTH, stdin);
    newMovie.title[strcspn(newMovie.title, "\n")] = 0; // Remove trailing newline

    printf("Enter rating (0.0 to 10.0): ");
    scanf("%f", &newMovie.rating);
    
    // Validate rating
    if (newMovie.rating < 0.0 || newMovie.rating > 10.0) {
        printf("Invalid rating! It must be between 0.0 and 10.0.\n");
        return;
    }

    printf("Enter your review: ");
    getchar(); // to consume the newline character
    fgets(newMovie.review, MAX_REVIEW_LENGTH, stdin);
    newMovie.review[strcspn(newMovie.review, "\n")] = 0; // Remove trailing newline

    movies[*count] = newMovie;
    (*count)++;
    printf("Movie added successfully!\n");
}

void displayMovies(const Movie movies[], int count) {
    if (count == 0) {
        printf("No movies to display.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nMovie %d:\n", i + 1);
        printf("Title: %s\n", movies[i].title);
        printf("Rating: %.1f\n", movies[i].rating);
        printf("Review: %s\n", movies[i].review);
    }
}

void saveMoviesToFile(const Movie movies[], int count) {
    FILE *file = fopen("movies.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s|%.1f|%s\n", movies[i].title, movies[i].rating, movies[i].review);
    }

    fclose(file);
}

void loadMoviesFromFile(Movie movies[], int *count) {
    FILE *file = fopen("movies.txt", "r");
    if (!file) {
        printf("No saved movies found. Starting fresh.\n");
        return;
    }

    *count = 0;
    while (*count < MAX_MOVIES && fscanf(file, "%99[^|]|%f|%299[^\n]\n", movies[*count].title, &movies[*count].rating, movies[*count].review) == 3) {
        (*count)++;
    }

    fclose(file);
}