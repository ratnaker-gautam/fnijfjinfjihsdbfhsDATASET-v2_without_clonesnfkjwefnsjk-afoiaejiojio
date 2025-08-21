//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Movie structure to hold information about each movie
typedef struct {
    char title[100];
    char genre[50];
    float rating;
} Movie;

// Function prototypes
void displayMenu();
void addMovie(Movie *movies, int *count);
void displayMovies(Movie *movies, int count);
void rateMovie(Movie *movies, int count);
void sortMovies(Movie *movies, int count);
void saveMovies(Movie *movies, int count);
void loadMovies(Movie *movies, int *count);

// Main function
int main() {
    Movie movies[100];
    int count = 0;
    int choice;

    // Load existing movies from file
    loadMovies(movies, &count);

    // Main program loop
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addMovie(movies, &count);
                break;
            case 2:
                displayMovies(movies, count);
                break;
            case 3:
                rateMovie(movies, count);
                break;
            case 4:
                sortMovies(movies, count);
                break;
            case 5:
                saveMovies(movies, count);
                printf("Movies saved successfully!\n");
                break;
            case 6:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

// Function to display the menu
void displayMenu() {
    printf("\n==== Movie Rating System ====\n");
    printf("1. Add Movie\n");
    printf("2. Display Movies\n");
    printf("3. Rate a Movie\n");
    printf("4. Sort Movies by Rating\n");
    printf("5. Save Movies to File\n");
    printf("6. Exit\n");
    printf("=============================\n");
    printf("Choose an option: ");
}

// Function to add a movie
void addMovie(Movie *movies, int *count) {
    if (*count >= 100) {
        printf("Movie list is full!\n");
        return;
    }

    printf("Enter movie title: ");
    getchar(); // to consume the newline character
    fgets(movies[*count].title, sizeof(movies[*count].title), stdin);
    movies[*count].title[strcspn(movies[*count].title, "\n")] = 0; // remove newline

    printf("Enter movie genre: ");
    fgets(movies[*count].genre, sizeof(movies[*count].genre), stdin);
    movies[*count].genre[strcspn(movies[*count].genre, "\n")] = 0; // remove newline

    printf("Enter movie rating (0.0 to 10.0): ");
    scanf("%f", &movies[*count].rating);

    (*count)++;
    printf("Movie added successfully!\n");
}

// Function to display the list of movies
void displayMovies(Movie *movies, int count) {
    if (count == 0) {
        printf("No movies in the list.\n");
        return;
    }

    printf("\n==== Movie List ====\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s | Genre: %s | Rating: %.1f\n", i + 1, movies[i].title, movies[i].genre, movies[i].rating);
    }
    printf("=====================\n");
}

// Function to rate a movie by title
void rateMovie(Movie *movies, int count) {
    char title[100];
    int found = 0;

    printf("Enter the title of the movie to rate: ");
    getchar(); // to consume the newline character
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = 0; // remove newline

    for (int i = 0; i < count; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            printf("Current rating: %.1f\n", movies[i].rating);
            printf("Enter new rating (0.0 to 10.0): ");
            scanf("%f", &movies[i].rating);
            printf("Rating updated successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Movie not found.\n");
    }
}

// Function to sort movies by their ratings
void sortMovies(Movie *movies, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (movies[j].rating < movies[j + 1].rating) {
                Movie temp = movies[j];
                movies[j] = movies[j + 1];
                movies[j + 1] = temp;
            }
        }
    }
    printf("Movies sorted by rating successfully!\n");
}

// Function to save movies to a file
void saveMovies(Movie *movies, int count) {
    FILE *file = fopen("movies.txt", "w");
    if (file == NULL) {
        printf("Could not open file for saving.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%.1f\n", movies[i].title, movies[i].genre, movies[i].rating);
    }
    fclose(file);
}

// Function to load movies from a file
void loadMovies(Movie *movies, int *count) {
    FILE *file = fopen("movies.txt", "r");
    if (file == NULL) {
        printf("No existing movie file found. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%99[^,],%49[^,],%f\n", movies[*count].title, movies[*count].genre, &movies[*count].rating) == 3) {
        (*count)++;
    }
    
    fclose(file);
    printf("Movies loaded successfully!\n");
}