//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define TITLE_LEN 100
#define RATING_LEN 10
#define MAX_REVIEW_LEN 500

typedef struct {
    char title[TITLE_LEN];
    char rating[RATING_LEN];
    char review[MAX_REVIEW_LEN];
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int count;
} MovieCollection;

// Function declarations
void addMovie(MovieCollection *collection);
void displayMovies(const MovieCollection *collection);
void searchMovie(const MovieCollection *collection);
void editMovie(MovieCollection *collection);
void deleteMovie(MovieCollection *collection);
void displayMenu();

int main() {
    MovieCollection collection = { .count = 0 };
    int choice;

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline character

        switch (choice) {
            case 1:
                addMovie(&collection);
                break;
            case 2:
                displayMovies(&collection);
                break;
            case 3:
                searchMovie(&collection);
                break;
            case 4:
                editMovie(&collection);
                break;
            case 5:
                deleteMovie(&collection);
                break;
            case 6:
                printf("Elementary! Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n==== Movie Rating System ====\n");
    printf("1. Add Movie\n");
    printf("2. Display Movies\n");
    printf("3. Search Movie\n");
    printf("4. Edit Movie\n");
    printf("5. Delete Movie\n");
    printf("6. Exit\n");
    printf("============================\n");
}

void addMovie(MovieCollection *collection) {
    if (collection->count >= MAX_MOVIES) {
        printf("The collection is full. Cannot add more movies!\n");
        return;
    }

    Movie *newMovie = &collection->movies[collection->count];
    printf("Enter movie title: ");
    fgets(newMovie->title, TITLE_LEN, stdin);
    newMovie->title[strcspn(newMovie->title, "\n")] = 0; // Remove newline

    printf("Enter movie rating: ");
    fgets(newMovie->rating, RATING_LEN, stdin);
    newMovie->rating[strcspn(newMovie->rating, "\n")] = 0; // Remove newline

    printf("Enter review (max 500 characters): ");
    fgets(newMovie->review, MAX_REVIEW_LEN, stdin);
    newMovie->review[strcspn(newMovie->review, "\n")] = 0; // Remove newline

    collection->count++;
    printf("A new movie has been added to the collection!\n");
}

void displayMovies(const MovieCollection *collection) {
    if (collection->count == 0) {
        printf("The collection is empty.\n");
        return;
    }

    printf("\n--- Movie Collection ---\n");
    for (int i = 0; i < collection->count; i++) {
        printf("Movie %d:\n", i + 1);
        printf("Title: %s\n", collection->movies[i].title);
        printf("Rating: %s\n", collection->movies[i].rating);
        printf("Review: %s\n", collection->movies[i].review);
        printf("-----------------------\n");
    }
}

void searchMovie(const MovieCollection *collection) {
    char title[TITLE_LEN];
    int found = 0;

    printf("Enter movie title to search: ");
    fgets(title, TITLE_LEN, stdin);
    title[strcspn(title, "\n")] = 0; // Remove newline

    for (int i = 0; i < collection->count; i++) {
        if (strcasecmp(collection->movies[i].title, title) == 0) {
            found = 1;
            printf("Found Movie:\n");
            printf("Title: %s\n", collection->movies[i].title);
            printf("Rating: %s\n", collection->movies[i].rating);
            printf("Review: %s\n", collection->movies[i].review);
            printf("-----------------------\n");
            break;
        }
    }

    if (!found) {
        printf("No movie found with the title: %s\n", title);
    }
}

void editMovie(MovieCollection *collection) {
    char title[TITLE_LEN];
    int found = 0;

    printf("Enter movie title to edit: ");
    fgets(title, TITLE_LEN, stdin);
    title[strcspn(title, "\n")] = 0; // Remove newline

    for (int i = 0; i < collection->count; i++) {
        if (strcasecmp(collection->movies[i].title, title) == 0) {
            found = 1;
            printf("Editing Movie: %s\n", collection->movies[i].title);

            printf("Enter new movie rating: ");
            fgets(collection->movies[i].rating, RATING_LEN, stdin);
            collection->movies[i].rating[strcspn(collection->movies[i].rating, "\n")] = 0; // Remove newline

            printf("Enter new review: ");
            fgets(collection->movies[i].review, MAX_REVIEW_LEN, stdin);
            collection->movies[i].review[strcspn(collection->movies[i].review, "\n")] = 0; // Remove newline

            printf("Movie updated successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("No movie found with the title: %s\n", title);
    }
}

void deleteMovie(MovieCollection *collection) {
    char title[TITLE_LEN];
    int found = 0;

    printf("Enter movie title to delete: ");
    fgets(title, TITLE_LEN, stdin);
    title[strcspn(title, "\n")] = 0; // Remove newline

    for (int i = 0; i < collection->count; i++) {
        if (strcasecmp(collection->movies[i].title, title) == 0) {
            found = 1;
            for (int j = i; j < collection->count - 1; j++) {
                collection->movies[j] = collection->movies[j + 1]; // Shift elements left
            }
            collection->count--;
            printf("Movie titled '%s' has been removed from the collection.\n", title);
            break;
        }
    }

    if (!found) {
        printf("No movie found with the title: %s\n", title);
    }
}