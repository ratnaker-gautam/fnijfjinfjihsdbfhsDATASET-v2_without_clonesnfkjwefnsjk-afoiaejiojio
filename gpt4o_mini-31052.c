//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE_LENGTH 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    int rating;
    int reviewCount;
} Movie;

void initializeMovies(Movie movies[], int *count) {
    *count = 0;  // Initialize movie count to 0
}

void addMovie(Movie movies[], int *count) {
    if (*count >= MAX_MOVIES) {
        printf("Movie list is full!\n");
        return;
    }
    
    Movie newMovie;
    printf("Enter movie title: ");
    getchar();  // Clear newline from input buffer
    fgets(newMovie.title, MAX_TITLE_LENGTH, stdin);
    newMovie.title[strcspn(newMovie.title, "\n")] = 0;  // Remove newline character
    newMovie.rating = 0;  // Initialize movie rating
    newMovie.reviewCount = 0; // No reviews initially

    movies[*count] = newMovie;
    (*count)++;
    printf("Movie '%s' added successfully!\n", newMovie.title);
}

void rateMovie(Movie movies[], int count) {
    char title[MAX_TITLE_LENGTH];
    printf("Enter the title of the movie you want to rate: ");
    getchar();  // Clear newline from input buffer
    fgets(title, MAX_TITLE_LENGTH, stdin);
    title[strcspn(title, "\n")] = 0;  // Remove newline character

    for (int i = 0; i < count; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            int rating;
            printf("Enter rating (1-5): ");
            scanf("%d", &rating);

            if (rating >= 1 && rating <= 5) {
                movies[i].rating += rating;
                movies[i].reviewCount += 1;
                printf("Rated '%s' with %d\n", movies[i].title, rating);
            } else {
                printf("Invalid rating! Please enter a number between 1 and 5.\n");
            }
            return;
        }
    }
    printf("Movie '%s' not found!\n", title);
}

void displayMovieStatistics(Movie movies[], int count) {
    if (count == 0) {
        printf("No movies to display.\n");
        return;
    }

    printf("\nMovie Statistics:\n");
    printf("%-30s %-10s %-10s\n", "Title", "Average Rating", "Reviews");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        double averageRating = movies[i].reviewCount > 0
            ? (double)movies[i].rating / movies[i].reviewCount : 0.0;
        
        printf("%-30s %-10.2f %-10d\n", movies[i].title, averageRating, movies[i].reviewCount);
    }
}

void saveMoviesToFile(Movie movies[], int count) {
    FILE *file = fopen("movies.txt", "w");
    if (file == NULL) {
        printf("Error: Unable to open file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%d,%d\n", movies[i].title, movies[i].rating, movies[i].reviewCount);
    }

    fclose(file);
    printf("Movies saved to 'movies.txt'.\n");
}

void loadMoviesFromFile(Movie movies[], int *count) {
    FILE *file = fopen("movies.txt", "r");
    if (file == NULL) {
        printf("No saved movies found.\n");
        return;
    }

    while (fscanf(file, "%99[^,],%d,%d\n", movies[*count].title, &movies[*count].rating, &movies[*count].reviewCount) == 3) {
        (*count)++;
    }

    fclose(file);
    printf("Movies loaded successfully. Total movies: %d\n", *count);
}

int main() {
    Movie movies[MAX_MOVIES];
    int movieCount;

    initializeMovies(movies, &movieCount);
    loadMoviesFromFile(movies, &movieCount);
    
    int choice;

    do {
        printf("\nMovie Rating System\n");
        printf("1. Add Movie\n");
        printf("2. Rate Movie\n");
        printf("3. Display Movie Statistics\n");
        printf("4. Save Movies\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addMovie(movies, &movieCount);
                break;
            case 2:
                rateMovie(movies, movieCount);
                break;
            case 3:
                displayMovieStatistics(movies, movieCount);
                break;
            case 4:
                saveMoviesToFile(movies, movieCount);
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}