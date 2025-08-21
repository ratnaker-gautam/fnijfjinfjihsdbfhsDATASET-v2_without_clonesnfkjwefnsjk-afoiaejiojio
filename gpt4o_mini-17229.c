//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE 100
#define MAX_RATING 10

typedef struct {
    char title[MAX_TITLE];
    float rating;
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int count;
} MovieDatabase;

// Function prototypes
void addMovie(MovieDatabase *db);
void displayMovies(MovieDatabase *db);
void searchMovie(MovieDatabase *db);
void rateMovie(MovieDatabase *db);

int main() {
    MovieDatabase db;
    db.count = 0;
    int choice;

    do {
        printf("\n--- Movie Rating System ---\n");
        printf("1. Add a movie\n");
        printf("2. Display all movies\n");
        printf("3. Search for a movie\n");
        printf("4. Rate a movie\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                addMovie(&db);
                break;
            case 2:
                displayMovies(&db);
                break;
            case 3:
                searchMovie(&db);
                break;
            case 4:
                rateMovie(&db);
                break;
            case 5:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

// Function to add a new movie
void addMovie(MovieDatabase *db) {
    if (db->count >= MAX_MOVIES) {
        printf("Movie database is full! Cannot add more movies.\n");
        return;
    }

    printf("Enter movie title: ");
    fgets(db->movies[db->count].title, MAX_TITLE, stdin);
    db->movies[db->count].title[strcspn(db->movies[db->count].title, "\n")] = '\0'; // Remove newline character

    db->movies[db->count].rating = 0;  // Initialize rating to 0
    db->count++;
    printf("Movie '%s' added successfully!\n", db->movies[db->count - 1].title);
}

// Function to display all movies
void displayMovies(MovieDatabase *db) {
    printf("\n--- List of Movies ---\n");
    if (db->count == 0) {
        printf("No movies in the database.\n");
        return;
    }
    for (int i = 0; i < db->count; i++) {
        printf("%d. %s - Rating: %.1f\n", i + 1, db->movies[i].title, db->movies[i].rating);
    }
}

// Function to search for a movie by title
void searchMovie(MovieDatabase *db) {
    char title[MAX_TITLE];
    printf("Enter movie title to search: ");
    fgets(title, MAX_TITLE, stdin);
    title[strcspn(title, "\n")] = '\0'; // Remove newline character

    for (int i = 0; i < db->count; i++) {
        if (strcasecmp(db->movies[i].title, title) == 0) {
            printf("Found movie: %s - Rating: %.1f\n", db->movies[i].title, db->movies[i].rating);
            return;
        }
    }
    printf("Movie '%s' not found in the database.\n", title);
}

// Function to rate a movie
void rateMovie(MovieDatabase *db) {
    char title[MAX_TITLE];
    float rating;
    printf("Enter movie title to rate: ");
    fgets(title, MAX_TITLE, stdin);
    title[strcspn(title, "\n")] = '\0'; // Remove newline character

    for (int i = 0; i < db->count; i++) {
        if (strcasecmp(db->movies[i].title, title) == 0) {
            printf("Current rating for '%s' is: %.1f\n", db->movies[i].title, db->movies[i].rating);
            printf("Enter new rating (0-10): ");
            scanf("%f", &rating);
            getchar(); // Consume newline
            if (rating < 0 || rating > MAX_RATING) {
                printf("Invalid rating! Must be between 0 and 10.\n");
            } else {
                db->movies[i].rating = rating;
                printf("Rating updated to %.1f for movie '%s'.\n", rating, db->movies[i].title);
            }
            return;
        }
    }
    printf("Movie '%s' not found in the database.\n", title);
}