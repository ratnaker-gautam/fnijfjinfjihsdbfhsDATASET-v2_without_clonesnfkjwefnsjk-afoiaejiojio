//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE 100
#define MAX_RATING 10

typedef struct {
    char title[MAX_TITLE];
    float rating;
    int year;
} Movie;

void displayMenu();
void addMovie(Movie movies[], int *count);
void displayMovies(const Movie movies[], int count);
void findMovieByTitle(const Movie movies[], int count);
void findMovieByRating(const Movie movies[], int count);
void saveMovies(const Movie movies[], int count);
void loadMovies(Movie movies[], int *count);

int main() {
    Movie movies[MAX_MOVIES];
    int count = 0;
    int choice;

    loadMovies(movies, &count);

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMovie(movies, &count);
                break;
            case 2:
                displayMovies(movies, count);
                break;
            case 3:
                findMovieByTitle(movies, count);
                break;
            case 4:
                findMovieByRating(movies, count);
                break;
            case 5:
                saveMovies(movies, count);
                break;
            case 0:
                printf("Exiting the Movie Rating System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
    
    return 0;
}

void displayMenu() {
    printf("\n--- Movie Rating System ---\n");
    printf("1. Add a movie\n");
    printf("2. Display all movies\n");
    printf("3. Find a movie by title\n");
    printf("4. Find movies by rating\n");
    printf("5. Save movies to file\n");
    printf("0. Exit\n");
}

void addMovie(Movie movies[], int *count) {
    if (*count < MAX_MOVIES) {
        printf("Enter movie title: ");
        getchar(); // To consume newline left by previous input
        fgets(movies[*count].title, MAX_TITLE, stdin);
        movies[*count].title[strcspn(movies[*count].title, "\n")] = 0; // Remove newline

        printf("Enter movie rating (0 to 10): ");
        scanf("%f", &movies[*count].rating);
        
        while (movies[*count].rating < 0 || movies[*count].rating > MAX_RATING) {
            printf("Rating must be between 0 and 10. Try again: ");
            scanf("%f", &movies[*count].rating);
        }
        
        printf("Enter movie year: ");
        scanf("%d", &movies[*count].year);

        (*count)++;
        printf("Movie '%s' added successfully!\n", movies[*count - 1].title);
    } else {
        printf("Movie list is full! Cannot add more movies.\n");
    }
}

void displayMovies(const Movie movies[], int count) {
    if (count == 0) {
        printf("No movies found.\n");
        return;
    }

    printf("\n--- List of Movies ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (Rating: %.1f, Year: %d)\n", i + 1, movies[i].title, movies[i].rating, movies[i].year);
    }
}

void findMovieByTitle(const Movie movies[], int count) {
    char title[MAX_TITLE];
    printf("Enter movie title to find: ");
    getchar();
    fgets(title, MAX_TITLE, stdin);
    title[strcspn(title, "\n")] = 0; // Remove newline

    for (int i = 0; i < count; i++) {
        if (strcasecmp(movies[i].title, title) == 0) {
            printf("Found movie: %s (Rating: %.1f, Year: %d)\n", movies[i].title, movies[i].rating, movies[i].year);
            return;
        }
    }
    printf("Movie '%s' not found.\n", title);
}

void findMovieByRating(const Movie movies[], int count) {
    float rating;
    printf("Enter minimum rating to search: ");
    scanf("%f", &rating);

    printf("\nMovies with rating >= %.1f:\n", rating);
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (movies[i].rating >= rating) {
            printf("%s (Rating: %.1f, Year: %d)\n", movies[i].title, movies[i].rating, movies[i].year);
            found = 1;
        }
    }
    if (!found) {
        printf("No movies found with rating >= %.1f.\n", rating);
    }
}

void saveMovies(const Movie movies[], int count) {
    FILE *file = fopen("movies.txt", "w");
    if (file == NULL) {
        printf("Error opening file to save movies.\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%f,%d\n", movies[i].title, movies[i].rating, movies[i].year);
    }
    fclose(file);
    printf("Movies saved successfully!\n");
}

void loadMovies(Movie movies[], int *count) {
    FILE *file = fopen("movies.txt", "r");
    if (file == NULL) {
        printf("No saved movies found.\n");
        return;
    }

    while (fscanf(file, "%99[^,],%f,%d\n", movies[*count].title, &movies[*count].rating, &movies[*count].year) == 3) {
        (*count)++;
    }
    
    fclose(file);
    printf("Movies loaded successfully!\n");
}