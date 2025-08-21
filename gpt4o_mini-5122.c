//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE_LENGTH 100
#define MAX_REVIEW_LENGTH 300

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char review[MAX_REVIEW_LENGTH];
    int rating; // From 1 to 5
} Movie;

typedef struct {
    Movie movies[MAX_MOVIES];
    int count;
} MovieCollection;

void initCollection(MovieCollection* collection) {
    collection->count = 0;
}

void addMovie(MovieCollection* collection) {
    if (collection->count < MAX_MOVIES) {
        printf("Enter movie title: ");
        fgets(collection->movies[collection->count].title, MAX_TITLE_LENGTH, stdin);
        collection->movies[collection->count].title[strcspn(collection->movies[collection->count].title, "\n")] = 0; // Remove newline

        printf("Enter your review: ");
        fgets(collection->movies[collection->count].review, MAX_REVIEW_LENGTH, stdin);
        collection->movies[collection->count].review[strcspn(collection->movies[collection->count].review, "\n")] = 0; // Remove newline

        while (1) {
            printf("Rate the movie (1-5): ");
            scanf("%d", &collection->movies[collection->count].rating);
            if (collection->movies[collection->count].rating >= 1 && collection->movies[collection->count].rating <= 5) {
                break;
            } else {
                printf("Invalid rating! Please enter a number between 1 and 5.\n");
            }
        }
        while (getchar() != '\n'); // Clear input buffer

        collection->count++;
        printf("Movie added successfully, dear reviewer!\n\n");
    } else {
        printf("Oh sweetie, you've reached the maximum number of movies in our collection.\n");
    }
}

void displayMovies(const MovieCollection* collection) {
    if (collection->count == 0) {
        printf("Our collection is empty, just like a heart longing for love...\n\n");
        return;
    }
    
    printf("Here are the romantic treasures in our collection:\n");
    for (int i = 0; i < collection->count; i++) {
        printf("%d. \"%s\"\n", i + 1, collection->movies[i].title);
        printf("   Review: %s\n", collection->movies[i].review);
        printf("   Rating: %d/5\n", collection->movies[i].rating);
        printf("   -------------------------------\n");
    }
}

void searchMovie(const MovieCollection* collection) {
    char searchTerm[MAX_TITLE_LENGTH];
    printf("Enter movie title to search: ");
    fgets(searchTerm, MAX_TITLE_LENGTH, stdin);
    searchTerm[strcspn(searchTerm, "\n")] = 0; // Remove newline

    printf("Searching for \"%s\" in our love stories...\n", searchTerm);
    int found = 0;
    
    for (int i = 0; i < collection->count; i++) {
        if (strstr(collection->movies[i].title, searchTerm) != NULL) {
            printf("Found: \"%s\" with a rating of %d/5\n", collection->movies[i].title, collection->movies[i].rating);
            found = 1;
        }
    }

    if (!found) {
        printf("Oh dear, it seems that movie is not in our collection...\n");
    }
}

void heartfeltGoodbye() {
    printf("\nThank you for sharing your love for movies with us! Until next time... 💖\n");
}

int main() {
    MovieCollection collection;
    initCollection(&collection);
    
    int choice;

    while (1) {
        printf("\n--- Romantic Movie Rating System ---\n");
        printf("1. Add a Movie\n");
        printf("2. Display Movies\n");
        printf("3. Search for a Movie\n");
        printf("4. Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);
        while (getchar() != '\n'); // Clear input buffer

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
                heartfeltGoodbye();
                exit(0);
            default:
                printf("Oh no! Please choose a valid option, just like choosing the right partner for love.\n");
                break;
        }
    }
    
    return 0;
}