//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// Define the rating system
typedef enum {
    G,
    PG,
    PG13,
    R,
    NC17
} Rating;

// Define the movie struct
typedef struct {
    char *title;
    Rating rating;
} Movie;

// Create a new movie
Movie *createMovie(char *title, Rating rating) {
    Movie *movie = malloc(sizeof(Movie));
    movie->title = title;
    movie->rating = rating;
    return movie;
}

// Print the movie information
void printMovie(Movie *movie) {
    printf("Title: %s\n", movie->title);
    printf("Rating: ");
    switch (movie->rating) {
        case G:
            printf("G");
            break;
        case PG:
            printf("PG");
            break;
        case PG13:
            printf("PG-13");
            break;
        case R:
            printf("R");
            break;
        case NC17:
            printf("NC-17");
            break;
    }
    printf("\n");
}

// Compare two movies by rating
int compareMovies(Movie *movie1, Movie *movie2) {
    return movie1->rating - movie2->rating;
}

// Sort an array of movies by rating
void sortMovies(Movie **movies, int numMovies) {
    qsort(movies, numMovies, sizeof(Movie *), (int (*)(const void *, const void *))compareMovies);
}

// Get the user's input for a movie
Movie *getUserInput() {
    char title[256];
    Rating rating;

    printf("Enter the movie title: ");
    scanf("%s", title);

    printf("Enter the movie rating (G, PG, PG-13, R, NC-17): ");
    char ratingStr[3];
    scanf("%s", ratingStr);

    if (strcmp(ratingStr, "G") == 0) {
        rating = G;
    } else if (strcmp(ratingStr, "PG") == 0) {
        rating = PG;
    } else if (strcmp(ratingStr, "PG-13") == 0) {
        rating = PG13;
    } else if (strcmp(ratingStr, "R") == 0) {
        rating = R;
    } else if (strcmp(ratingStr, "NC-17") == 0) {
        rating = NC17;
    } else {
        printf("Invalid rating. Please try again.\n");
        return NULL;
    }

    return createMovie(title, rating);
}

// Print the menu of options
void printMenu() {
    printf("1. Add a movie\n");
    printf("2. Print the list of movies\n");
    printf("3. Sort the list of movies by rating\n");
    printf("4. Quit\n");
    printf("Enter your choice: ");
}

// Get the user's choice from the menu
int getChoice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

// Main function
int main() {
    // Create an array of movies
    Movie *movies[100];
    int numMovies = 0;

    // Main loop
    while (1) {
        // Print the menu
        printMenu();

        // Get the user's choice
        int choice = getChoice();

        // Process the user's choice
        switch (choice) {
            case 1:
                // Add a movie
                Movie *movie = getUserInput();
                if (movie != NULL) {
                    movies[numMovies++] = movie;
                }
                break;
            case 2:
                // Print the list of movies
                for (int i = 0; i < numMovies; i++) {
                    printMovie(movies[i]);
                }
                break;
            case 3:
                // Sort the list of movies by rating
                sortMovies(movies, numMovies);
                break;
            case 4:
                // Quit
                return 0;
            default:
                // Invalid choice
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}