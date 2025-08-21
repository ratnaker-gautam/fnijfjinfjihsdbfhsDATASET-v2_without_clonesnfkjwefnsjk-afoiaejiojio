//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define TITLE_LENGTH 100
#define REVIEW_LENGTH 250

typedef struct {
    char title[TITLE_LENGTH];
    float rating;
    char review[REVIEW_LENGTH];
} Movie;

void displayMovie(Movie movie) {
    printf("Title: %s\n", movie.title);
    printf("Rating: %.1f\n", movie.rating);
    printf("Review: %s\n", movie.review);
    printf("-------------------------------\n");
}

void addMovie(Movie movies[], int *count) {
    if (*count >= MAX_MOVIES) {
        printf("Maximum movie limit reached! Can't add more movies.\n");
        return;
    }

    Movie newMovie;

    printf("Enter movie title: ");
    getchar(); // Clear the newline character from the buffer
    fgets(newMovie.title, TITLE_LENGTH, stdin);
    newMovie.title[strcspn(newMovie.title, "\n")] = 0; // Remove newline character

    printf("Enter movie rating (0.0 - 10.0): ");
    scanf("%f", &newMovie.rating);

    if (newMovie.rating < 0 || newMovie.rating > 10) {
        printf("Invalid rating! Please enter a rating between 0.0 and 10.0.\n");
        return;
    }

    printf("Write a short review: ");
    getchar(); // Clear the newline character from the buffer
    fgets(newMovie.review, REVIEW_LENGTH, stdin);
    newMovie.review[strcspn(newMovie.review, "\n")] = 0; // Remove newline character

    movies[*count] = newMovie;
    (*count)++;

    printf("Successfully added the movie: %s\n", newMovie.title);
}

void listMovies(Movie movies[], int count) {
    if (count == 0) {
        printf("No movies to display yet! Add some movies first.\n");
        return;
    }
    
    printf("Here are the movies you have rated:\n");
    for (int i = 0; i < count; i++) {
        displayMovie(movies[i]);
    }
}

void searchMovie(Movie movies[], int count) {
    if (count == 0) {
        printf("No movies to search in! Add some movies first.\n");
        return;
    }

    char title[TITLE_LENGTH];
    printf("Enter movie title to search: ");
    getchar(); // Clear the newline character from the buffer
    fgets(title, TITLE_LENGTH, stdin);
    title[strcspn(title, "\n")] = 0; // Remove newline character

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            displayMovie(movies[i]);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Movie not found in your list!\n");
    }
}

void saveMovies(Movie movies[], int count) {
    FILE *file = fopen("movies.txt", "w");
    if (!file) {
        perror("Error opening file for writing");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n%.1f\n%s\n", movies[i].title, movies[i].rating, movies[i].review);
    }
    fclose(file);
    printf("Movies saved successfully to movies.txt!\n");
}

void loadMovies(Movie movies[], int *count) {
    FILE *file = fopen("movies.txt", "r");
    if (!file) {
        printf("No saved movies found. Start adding movies!\n");
        return;
    }

    while (fscanf(file, "%99[^\n]\n%f\n%249[^\n]\n", movies[*count].title, &movies[*count].rating, movies[*count].review) != EOF) {
        (*count)++;
    }
    fclose(file);
    printf("Movies loaded successfully! You have %d movies.\n", *count);
}

void displayMenu() {
    printf("\nMovie Rating System\n");
    printf("-------------------------------\n");
    printf("1. Add Movie\n");
    printf("2. List Movies\n");
    printf("3. Search Movie\n");
    printf("4. Save Movies\n");
    printf("5. Load Movies\n");
    printf("6. Exit\n");
    printf("-------------------------------\n");
}

int main() {
    Movie movies[MAX_MOVIES];
    int count = 0;
    int choice;

    loadMovies(movies, &count);

    do {
        displayMenu();
        printf("Enter your choice (1-6): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMovie(movies, &count);
                break;
            case 2:
                listMovies(movies, count);
                break;
            case 3:
                searchMovie(movies, count);
                break;
            case 4:
                saveMovies(movies, count);
                break;
            case 5:
                loadMovies(movies, &count);
                break;
            case 6:
                printf("Thank you for using the Movie Rating System! Goodbye!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}