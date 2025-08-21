//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define TITLE_MAX_LENGTH 100
#define REVIEW_MAX_LENGTH 500

typedef struct {
    char title[TITLE_MAX_LENGTH];
    float rating;
    char review[REVIEW_MAX_LENGTH];
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int count;
} MovieDatabase;

void initDatabase(MovieDatabase *db) {
    db->count = 0;
}

void addMovie(MovieDatabase *db, const char *title, float rating, const char *review) {
    if (db->count >= MAX_MOVIES) {
        printf("Database is full! Cannot add more movies.\n");
        return;
    }
    strncpy(db->movies[db->count].title, title, TITLE_MAX_LENGTH);
    db->movies[db->count].rating = rating;
    strncpy(db->movies[db->count].review, review, REVIEW_MAX_LENGTH);
    db->count++;
}

void displayMovies(const MovieDatabase *db) {
    if (db->count == 0) {
        printf("No movies in the database.\n");
        return;
    }
    for (int i = 0; i < db->count; i++) {
        printf("Movie #%d\n", i + 1);
        printf("Title: %s\n", db->movies[i].title);
        printf("Rating: %.1f\n", db->movies[i].rating);
        printf("Review: %s\n\n", db->movies[i].review);
    }
}

void filterMoviesByRating(const MovieDatabase *db, float minRating) {
    printf("Movies with rating greater than or equal to %.1f:\n", minRating);
    int found = 0;
    for (int i = 0; i < db->count; i++) {
        if (db->movies[i].rating >= minRating) {
            printf("Title: %s, Rating: %.1f\n", db->movies[i].title, db->movies[i].rating);
            found = 1;
        }
    }
    if (!found) {
        printf("No movies found with the specified rating.\n");
    }
}

void searchMovieByTitle(const MovieDatabase *db, const char *title) {
    int found = 0;
    for (int i = 0; i < db->count; i++) {
        if (strcasecmp(db->movies[i].title, title) == 0) {
            printf("Found movie:\n");
            printf("Title: %s\n", db->movies[i].title);
            printf("Rating: %.1f\n", db->movies[i].rating);
            printf("Review: %s\n\n", db->movies[i].review);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("No movie found with title: %s\n", title);
    }
}

void saveDatabaseToFile(const MovieDatabase *db, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Cannot open file for writing: %s\n", filename);
        return;
    }
    fwrite(db, sizeof(MovieDatabase), 1, file);
    fclose(file);
    printf("Database saved to %s\n", filename);
}

void loadDatabaseFromFile(MovieDatabase *db, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Cannot open file for reading: %s\n", filename);
        return;
    }
    fread(db, sizeof(MovieDatabase), 1, file);
    fclose(file);
    printf("Database loaded from %s\n", filename);
}

int main() {
    MovieDatabase db;
    initDatabase(&db);

    int choice;
    char title[TITLE_MAX_LENGTH];
    float rating;
    char review[REVIEW_MAX_LENGTH];
    char filename[100];

    do {
        printf("\nMovie Rating System\n");
        printf("1. Add Movie\n");
        printf("2. Display Movies\n");
        printf("3. Filter Movies by Rating\n");
        printf("4. Search Movie by Title\n");
        printf("5. Save Database to File\n");
        printf("6. Load Database from File\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // To consume the newline character
        
        switch (choice) {
            case 1:
                printf("Enter movie title: ");
                fgets(title, TITLE_MAX_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0;  // Remove newline character
                printf("Enter rating (0.0 - 10.0): ");
                scanf("%f", &rating);
                getchar();  // To consume the newline character
                printf("Enter review: ");
                fgets(review, REVIEW_MAX_LENGTH, stdin);
                review[strcspn(review, "\n")] = 0;  // Remove newline character
                addMovie(&db, title, rating, review);
                break;
            case 2:
                displayMovies(&db);
                break;
            case 3:
                printf("Enter minimum rating to filter: ");
                scanf("%f", &rating);
                filterMoviesByRating(&db, rating);
                break;
            case 4:
                printf("Enter movie title to search: ");
                fgets(title, TITLE_MAX_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0;  // Remove newline character
                searchMovieByTitle(&db, title);
                break;
            case 5:
                printf("Enter filename to save data: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0;  // Remove newline
                saveDatabaseToFile(&db, filename);
                break;
            case 6:
                printf("Enter filename to load data: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0;  // Remove newline
                loadDatabaseFromFile(&db, filename);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}