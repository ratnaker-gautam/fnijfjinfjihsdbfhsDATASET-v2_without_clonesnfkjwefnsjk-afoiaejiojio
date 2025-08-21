//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE_LENGTH 100
#define MAX_GENRE_LENGTH 30

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    int rating; // Rating out of 10
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int count;
} MovieDatabase;

// Function declarations
void addMovie(MovieDatabase *db);
void displayMovies(const MovieDatabase *db);
void saveMoviesToFile(const MovieDatabase *db, const char *filename);
void loadMoviesFromFile(MovieDatabase *db, const char *filename);
void clearInputBuffer();

// Function to add a movie to the database
void addMovie(MovieDatabase *db) {
    if (db->count >= MAX_MOVIES) {
        printf("Database is full! Cannot add more movies.\n");
        return;
    }

    Movie newMovie;

    printf("Enter movie title: ");
    fgets(newMovie.title, MAX_TITLE_LENGTH, stdin);
    newMovie.title[strcspn(newMovie.title, "\n")] = '\0'; // Remove newline

    printf("Enter movie genre: ");
    fgets(newMovie.genre, MAX_GENRE_LENGTH, stdin);
    newMovie.genre[strcspn(newMovie.genre, "\n")] = '\0'; // Remove newline

    printf("Enter movie rating (0 to 10): ");
    scanf("%d", &newMovie.rating);
    clearInputBuffer();

    if (newMovie.rating < 0 || newMovie.rating > 10) {
        printf("Invalid rating! Rating must be between 0 and 10.\n");
        return;
    }

    db->movies[db->count] = newMovie;
    db->count++;
    printf("Movie added successfully!\n");
}

// Function to display all movies
void displayMovies(const MovieDatabase *db) {
    if (db->count == 0) {
        printf("No movies to display.\n");
        return;
    }

    printf("\nList of Movies:\n");
    for (int i = 0; i < db->count; i++) {
        printf("Title: %s | Genre: %s | Rating: %d/10\n", 
            db->movies[i].title, db->movies[i].genre, db->movies[i].rating);
    }
    printf("\n");
}

// Function to save movies to a file
void saveMoviesToFile(const MovieDatabase *db, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < db->count; i++) {
        fprintf(file, "%s;%s;%d\n", db->movies[i].title, db->movies[i].genre, db->movies[i].rating);
    }

    fclose(file);
    printf("Movies saved to %s successfully!\n", filename);
}

// Function to load movies from a file
void loadMoviesFromFile(MovieDatabase *db, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading.\n");
        return;
    }

    db->count = 0;
    while (fscanf(file, "%99[^;];%29[^;];%d\n", 
        db->movies[db->count].title, 
        db->movies[db->count].genre, 
        &db->movies[db->count].rating) == 3) {
        db->count++;
        if (db->count >= MAX_MOVIES) break;
    }

    fclose(file);
    printf("Movies loaded from %s successfully!\n", filename);
}

// Function to clear the input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// Main function
int main() {
    MovieDatabase db;
    db.count = 0;

    int choice;
    char filename[] = "movies.txt";

    loadMoviesFromFile(&db, filename);

    do {
        printf("\n--- Movie Rating System ---\n");
        printf("1. Add Movie\n");
        printf("2. Display Movies\n");
        printf("3. Save Movies\n");
        printf("4. Load Movies\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                addMovie(&db);
                break;
            case 2:
                displayMovies(&db);
                break;
            case 3:
                saveMoviesToFile(&db, filename);
                break;
            case 4:
                loadMoviesFromFile(&db, filename);
                break;
            case 5:
                printf("Exiting the program. Bye!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}