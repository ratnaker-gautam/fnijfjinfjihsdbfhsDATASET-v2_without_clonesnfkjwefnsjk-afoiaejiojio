//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 50
#define TITLE_LENGTH 100
#define REVIEW_LENGTH 500

typedef struct {
    char title[TITLE_LENGTH];
    float rating;
    char review[REVIEW_LENGTH];
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int count;
} MovieCollection;

void addMovie(MovieCollection *collection) {
    if (collection->count >= MAX_MOVIES) {
        printf("Movie collection is full!\n");
        return;
    }

    Movie newMovie;

    printf("Enter movie title: ");
    getchar(); // To consume leftover newline character
    fgets(newMovie.title, TITLE_LENGTH, stdin);
    newMovie.title[strcspn(newMovie.title, "\n")] = 0; // Remove newline

    printf("Enter movie rating (0.0 - 10.0): ");
    scanf("%f", &newMovie.rating);

    if (newMovie.rating < 0.0 || newMovie.rating > 10.0) {
        printf("Error: Rating should be between 0.0 and 10.0!\n");
        return;
    }

    printf("Enter review: ");
    getchar(); // To consume leftover newline
    fgets(newMovie.review, REVIEW_LENGTH, stdin);
    newMovie.review[strcspn(newMovie.review, "\n")] = 0; // Remove newline

    collection->movies[collection->count] = newMovie;
    collection->count++;
    printf("Movie added successfully!\n");
}

void displayMovies(const MovieCollection *collection) {
    if (collection->count == 0) {
        printf("No movies to display.\n");
        return;
    }

    printf("\n====================== Movie Collection ======================\n");
    for (int i = 0; i < collection->count; i++) {
        printf("Movie %d: \n", i + 1);
        printf("Title: %s\n", collection->movies[i].title);
        printf("Rating: %.1f\n", collection->movies[i].rating);
        printf("Review: %s\n", collection->movies[i].review);
        printf("-----------------------------------------------------------\n");
    }
}

void findMovie(const MovieCollection *collection) {
    char searchTitle[TITLE_LENGTH];
    printf("Enter the title of the movie to search: ");
    getchar(); // To consume leftover newline
    fgets(searchTitle, TITLE_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline 

    int found = 0;
    for (int i = 0; i < collection->count; i++) {
        if (strcmp(collection->movies[i].title, searchTitle) == 0) {
            printf("Found movie:\n");
            printf("Title: %s\n", collection->movies[i].title);
            printf("Rating: %.1f\n", collection->movies[i].rating);
            printf("Review: %s\n", collection->movies[i].review);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Movie not found!\n");
    }
}

void removeMovie(MovieCollection *collection) {
    if (collection->count == 0) {
        printf("No movies to remove.\n");
        return;
    }

    char removeTitle[TITLE_LENGTH];
    printf("Enter movie title to remove: ");
    getchar(); // To consume leftover newline
    fgets(removeTitle, TITLE_LENGTH, stdin);
    removeTitle[strcspn(removeTitle, "\n")] = 0; // Remove newline

    int found = 0;
    for (int i = 0; i < collection->count; i++) {
        if (strcmp(collection->movies[i].title, removeTitle) == 0) {
            for (int j = i; j < collection->count - 1; j++) {
                collection->movies[j] = collection->movies[j + 1];
            }
            collection->count--;
            found = 1;
            printf("Movie removed successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("Movie not found!\n");
    }
}

void showMenu() {
    printf("\n====================== Movie Rating System ======================\n");
    printf("1. Add Movie\n");
    printf("2. Display Movies\n");
    printf("3. Find Movie\n");
    printf("4. Remove Movie\n");
    printf("5. Exit\n");
    printf("Select an option: ");
}

int main() {
    MovieCollection collection;
    collection.count = 0;

    while (1) {
        showMenu();
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addMovie(&collection);
                break;
            case 2:
                displayMovies(&collection);
                break;
            case 3:
                findMovie(&collection);
                break;
            case 4:
                removeMovie(&collection);
                break;
            case 5:
                printf("Exiting the Movie Rating System. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}