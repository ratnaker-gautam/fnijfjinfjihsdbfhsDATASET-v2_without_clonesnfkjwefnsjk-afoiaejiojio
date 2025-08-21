//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE 50
#define MAX_RATING 10

typedef struct {
    char title[MAX_TITLE];
    float rating;
} Movie;

void addMovie(Movie movies[], int *count);
void displayMovies(const Movie movies[], int count);
void rateMovie(Movie movies[], int count);
void sortMovies(Movie movies[], int count);
void saveToFile(const Movie movies[], int count);
void loadFromFile(Movie movies[], int *count);
void displayMenu();
void clearInputBuffer();

int main() {
    Movie movies[MAX_MOVIES];
    int movieCount = 0;
    int choice;

    loadFromFile(movies, &movieCount);

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                addMovie(movies, &movieCount);
                break;
            case 2:
                rateMovie(movies, movieCount);
                break;
            case 3:
                displayMovies(movies, movieCount);
                break;
            case 4:
                sortMovies(movies, movieCount);
                break;
            case 5:
                saveToFile(movies, movieCount);
                printf("Movies saved to file.\n");
                break;
            case 6:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}

void addMovie(Movie movies[], int *count) {
    if (*count >= MAX_MOVIES) {
        printf("Movie list is full!\n");
        return;
    }

    printf("Enter movie title: ");
    fgets(movies[*count].title, MAX_TITLE, stdin);
    movies[*count].title[strcspn(movies[*count].title, "\n")] = 0; // Remove newline
    movies[*count].rating = 0.0; // Initial rating as 0
    (*count)++;
    printf("Movie added successfully!\n");
}

void displayMovies(const Movie movies[], int count) {
    if (count == 0) {
        printf("No movies to display.\n");
        return;
    }

    printf("\n--- Movie List ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (Rating: %.1f)\n", i + 1, movies[i].title, movies[i].rating);
    }
    printf("------------------\n");
}

void rateMovie(Movie movies[], int count) {
    if (count == 0) {
        printf("No movies to rate.\n");
        return;
    }

    printf("Enter the number of the movie to rate (1-%d): ", count);
    int movieIndex;
    scanf("%d", &movieIndex);
    clearInputBuffer();

    if (movieIndex < 1 || movieIndex > count) {
        printf("Invalid movie selection.\n");
        return;
    }

    printf("Enter your rating for '%s' (0-10): ", movies[movieIndex - 1].title);
    float rating;
    scanf("%f", &rating);
    clearInputBuffer();

    if (rating < 0 || rating > MAX_RATING) {
        printf("Rating should be between 0 and 10.\n");
        return;
    }

    movies[movieIndex - 1].rating = rating;
    printf("Rating updated successfully!\n");
}

void sortMovies(Movie movies[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (movies[j].rating < movies[j + 1].rating) {
                Movie temp = movies[j];
                movies[j] = movies[j + 1];
                movies[j + 1] = temp;
            }
        }
    }
    printf("Movies sorted by rating in descending order.\n");
}

void saveToFile(const Movie movies[], int count) {
    FILE *file = fopen("movies.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%.1f\n", movies[i].title, movies[i].rating);
    }

    fclose(file);
}

void loadFromFile(Movie movies[], int *count) {
    FILE *file = fopen("movies.txt", "r");
    if (file == NULL) {
        printf("No saved movie data found, starting fresh.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%f\n", movies[*count].title, &movies[*count].rating) != EOF) {
        (*count)++;
    }

    fclose(file);
}

void displayMenu() {
    printf("\n--- Movie Rating System ---\n");
    printf("1. Add a Movie\n");
    printf("2. Rate a Movie\n");
    printf("3. Display Movies\n");
    printf("4. Sort Movies by Rating\n");
    printf("5. Save to File\n");
    printf("6. Exit\n");
}

void clearInputBuffer() {
    while (getchar() != '\n');
}