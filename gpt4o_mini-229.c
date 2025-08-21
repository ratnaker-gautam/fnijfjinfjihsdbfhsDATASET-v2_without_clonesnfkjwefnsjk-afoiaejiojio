//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE_LENGTH 100
#define MAX_REVIEW_LENGTH 500

typedef struct {
    char title[MAX_TITLE_LENGTH];
    float rating;
    char review[MAX_REVIEW_LENGTH];
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int count;
} MovieRatingSystem;

void initializeSystem(MovieRatingSystem *system) {
    system->count = 0;
    printf("Movie Rating System Initialized. You can now add movie ratings.\n");
}

void addMovie(MovieRatingSystem *system, const char *title, float rating, const char *review) {
    if (system->count >= MAX_MOVIES) {
        printf("Maximum movie limit reached. Cannot add more movies.\n");
        return;
    }
    strncpy(system->movies[system->count].title, title, MAX_TITLE_LENGTH);
    system->movies[system->count].rating = rating;
    strncpy(system->movies[system->count].review, review, MAX_REVIEW_LENGTH);
    system->count++;
    printf("Movie '%s' has been added with a rating of %.1f.\n", title, rating);
}

void displayMovies(const MovieRatingSystem *system) {
    if (system->count == 0) {
        printf("No movies to display.\n");
        return;
    }
    printf("Current Movies Rating:\n");
    for (int i = 0; i < system->count; i++) {
        printf("Title: %s\n", system->movies[i].title);
        printf("Rating: %.1f\n", system->movies[i].rating);
        printf("Review: %s\n", system->movies[i].review);
        printf("------------------------------\n");
    }
}

void calculateAverageRating(const MovieRatingSystem *system) {
    if (system->count == 0) {
        printf("No movies present to calculate average rating.\n");
        return;
    }
    float total = 0;
    for (int i = 0; i < system->count; i++) {
        total += system->movies[i].rating;
    }
    float average = total / system->count;
    printf("Average Rating of all movies: %.2f\n", average);
}

void saveMoviesToFile(const MovieRatingSystem *system) {
    FILE *file = fopen("movies.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < system->count; i++) {
        fprintf(file, "%s,%.1f,%s\n", system->movies[i].title, system->movies[i].rating, system->movies[i].review);
    }
    fclose(file);
    printf("Movies saved to movies.txt successfully.\n");
}

void loadMoviesFromFile(MovieRatingSystem *system) {
    FILE *file = fopen("movies.txt", "r");
    if (!file) {
        printf("No saved movie data found.\n");
        return;
    }
    while (fscanf(file, "%99[^,],%f,%499[^\n]\n", system->movies[system->count].title,
                  &system->movies[system->count].rating, system->movies[system->count].review) == 3) {
        system->count++;
    }
    fclose(file);
    printf("Movies loaded successfully. Total movies: %d\n", system->count);
}

void displayMenu() {
    printf("\nMenu:\n");
    printf("1. Add Movie\n");
    printf("2. Display Movies\n");
    printf("3. Calculate Average Rating\n");
    printf("4. Save Movies to File\n");
    printf("5. Load Movies from File\n");
    printf("6. Exit\n");
}

int main() {
    MovieRatingSystem system;
    initializeSystem(&system);

    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline character

        char title[MAX_TITLE_LENGTH];
        float rating;
        char review[MAX_REVIEW_LENGTH];

        switch (choice) {
            case 1:
                printf("Enter movie title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = '\0'; // Remove newline
                printf("Enter rating (0.0 - 10.0): ");
                scanf("%f", &rating);
                getchar(); // Consume the newline character
                printf("Enter review: ");
                fgets(review, MAX_REVIEW_LENGTH, stdin);
                review[strcspn(review, "\n")] = '\0'; // Remove newline
                addMovie(&system, title, rating, review);
                break;
            case 2:
                displayMovies(&system);
                break;
            case 3:
                calculateAverageRating(&system);
                break;
            case 4:
                saveMoviesToFile(&system);
                break;
            case 5:
                loadMoviesFromFile(&system);
                break;
            case 6:
                printf("Exiting the Movie Rating System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    } while (choice != 6);

    return 0;
}