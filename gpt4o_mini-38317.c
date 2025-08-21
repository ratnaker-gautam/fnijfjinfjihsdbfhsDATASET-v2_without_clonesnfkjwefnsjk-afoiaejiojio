//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum number of movies
#define MAX_MOVIES 100
#define TITLE_LENGTH 100

// Structure to hold movie information
typedef struct {
    char title[TITLE_LENGTH];
    float rating;
    int year;
    char genre[30];
} Movie;

// Function prototypes
void addMovie(Movie movies[], int *count);
void displayMovies(const Movie movies[], int count);
void saveMovies(const Movie movies[], int count, const char *filename);
void loadMovies(Movie movies[], int *count, const char *filename);
void updateRating(Movie movies[], int count);
void displayMenu();

int main() {
    Movie movies[MAX_MOVIES];
    int count = 0;
    int choice;
    const char *filename = "movies.txt";

    loadMovies(movies, &count, filename);

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addMovie(movies, &count);
                break;
            case 2:
                displayMovies(movies, count);
                break;
            case 3:
                updateRating(movies, count);
                break;
            case 4:
                saveMovies(movies, count, filename);
                break;
            case 5:
                printf("Exiting the program...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void displayMenu() {
    printf("\n--- Movie Rating System ---\n");
    printf("1. Add Movie\n");
    printf("2. Display Movies\n");
    printf("3. Update Movie Rating\n");
    printf("4. Save Movies\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

void addMovie(Movie movies[], int *count) {
    if (*count >= MAX_MOVIES) {
        printf("No space to add more movies.\n");
        return;
    }
    printf("Enter movie title: ");
    getchar(); // Clear newline character from buffer
    fgets(movies[*count].title, TITLE_LENGTH, stdin);
    movies[*count].title[strcspn(movies[*count].title, "\n")] = 0; // Remove trailing newline
    printf("Enter movie year: ");
    scanf("%d", &movies[*count].year);
    printf("Enter movie genre: ");
    getchar(); // Clear newline character from buffer
    fgets(movies[*count].genre, 30, stdin);
    movies[*count].genre[strcspn(movies[*count].genre, "\n")] = 0; // Remove trailing newline
    printf("Enter movie rating (0.0 to 10.0): ");
    scanf("%f", &movies[*count].rating);
    (*count)++;
    printf("Movie added successfully!\n");
}

void displayMovies(const Movie movies[], int count) {
    if (count == 0) {
        printf("No movies to display.\n");
        return;
    }
    printf("\nMovies:\n");
    for (int i = 0; i < count; i++) {
        printf("Title: %s | Year: %d | Genre: %s | Rating: %.1f\n",
               movies[i].title, movies[i].year, movies[i].genre, movies[i].rating);
    }
}

void updateRating(Movie movies[], int count) {
    char title[TITLE_LENGTH];
    printf("Enter the title of the movie to update: ");
    getchar(); // Clear newline character from the buffer
    fgets(title, TITLE_LENGTH, stdin);
    title[strcspn(title, "\n")] = 0; // Remove trailing newline

    for (int i = 0; i < count; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            printf("Current rating: %.1f\n", movies[i].rating);
            printf("Enter new rating (0.0 to 10.0): ");
            scanf("%f", &movies[i].rating);
            printf("Rating updated successfully!\n");
            return;
        }
    }
    printf("Movie not found.\n");
}

void saveMovies(const Movie movies[], int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s|%d|%s|%.1f\n", movies[i].title, movies[i].year, movies[i].genre, movies[i].rating);
    }
    fclose(file);
    printf("Movies saved successfully!\n");
}

void loadMovies(Movie movies[], int *count, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("No saved movies found.\n");
        return;
    }

    while (fscanf(file, " %99[^|]|%d|%29[^|]|%f\n", movies[*count].title, &movies[*count].year, 
           movies[*count].genre, &movies[*count].rating) == 4) {
        (*count)++;
    }
    fclose(file);
    printf("Movies loaded successfully!\n");
}