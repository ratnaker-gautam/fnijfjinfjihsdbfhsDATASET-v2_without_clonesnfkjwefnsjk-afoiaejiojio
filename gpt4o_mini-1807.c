//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100

typedef struct {
    char title[100];
    char director[100];
    int year;
    float rating; // Rating between 0.0 to 10.0
} Movie;

void addMovie(Movie *movies, int *count);
void displayMovies(Movie *movies, int count);
void searchMovie(Movie *movies, int count);
void rateMovie(Movie *movies, int count);
void sortMovies(Movie *movies, int count);
void saveMoviesToFile(Movie *movies, int count);
void loadMoviesFromFile(Movie *movies, int *count);

int main() {
    int count = 0;
    Movie movies[MAX_MOVIES];
    int choice;

    loadMoviesFromFile(movies, &count);

    do {
        printf("\n=== Movie Rating System ===\n");
        printf("1. Add Movie\n");
        printf("2. Display Movies\n");
        printf("3. Search Movie\n");
        printf("4. Rate Movie\n");
        printf("5. Sort Movies by Rating\n");
        printf("6. Save Movies to File\n");
        printf("7. Load Movies from File\n");
        printf("0. Exit\n");
        printf("Please select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMovie(movies, &count);
                break;
            case 2:
                displayMovies(movies, count);
                break;
            case 3:
                searchMovie(movies, count);
                break;
            case 4:
                rateMovie(movies, count);
                break;
            case 5:
                sortMovies(movies, count);
                break;
            case 6:
                saveMoviesToFile(movies, count);
                break;
            case 7:
                loadMoviesFromFile(movies, &count);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void addMovie(Movie *movies, int *count) {
    if (*count >= MAX_MOVIES) {
        printf("Cannot add more movies. Maximum limit reached.\n");
        return;
    }
    
    printf("Enter movie title: ");
    getchar(); // To consume the newline character left by previous input
    fgets(movies[*count].title, sizeof(movies[*count].title), stdin);
    movies[*count].title[strcspn(movies[*count].title, "\n")] = 0; // Remove newline

    printf("Enter director: ");
    fgets(movies[*count].director, sizeof(movies[*count].director), stdin);
    movies[*count].director[strcspn(movies[*count].director, "\n")] = 0; // Remove newline

    printf("Enter year: ");
    scanf("%d", &movies[*count].year);

    movies[*count].rating = 0.0; // Initial rating is 0.0
    (*count)++;
    
    printf("Movie added successfully!\n");
}

void displayMovies(Movie *movies, int count) {
    if (count == 0) {
        printf("No movies to display.\n");
        return;
    }

    printf("\n=== Movie List ===\n");
    for (int i = 0; i < count; i++) {
        printf("Title: %s\n", movies[i].title);
        printf("Director: %s\n", movies[i].director);
        printf("Year: %d\n", movies[i].year);
        printf("Rating: %.1f\n", movies[i].rating);
        printf("-----------------------\n");
    }
}

void searchMovie(Movie *movies, int count) {
    char searchTitle[100];
    printf("Enter movie title to search: ");
    getchar(); // To consume the newline character
    fgets(searchTitle, sizeof(searchTitle), stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline
    
    for (int i = 0; i < count; i++) {
        if (strcmp(movies[i].title, searchTitle) == 0) {
            printf("Movie found!\n");
            printf("Title: %s\n", movies[i].title);
            printf("Director: %s\n", movies[i].director);
            printf("Year: %d\n", movies[i].year);
            printf("Rating: %.1f\n", movies[i].rating);
            return;
        }
    }
    printf("Movie not found.\n");
}

void rateMovie(Movie *movies, int count) {
    char title[100];
    float rating;
    
    printf("Enter movie title to rate: ");
    getchar(); // To consume the newline character
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = 0; // Remove newline
    
    for (int i = 0; i < count; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            printf("Enter rating (0.0 to 10.0): ");
            scanf("%f", &rating);
            if (rating < 0.0 || rating > 10.0) {
                printf("Invalid rating! Please enter a value between 0.0 and 10.0.\n");
            } else {
                movies[i].rating = rating;
                printf("Rating updated successfully!\n");
            }
            return;
        }
    }
    printf("Movie not found for rating.\n");
}

void sortMovies(Movie *movies, int count) {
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

void saveMoviesToFile(Movie *movies, int count) {
    FILE *file = fopen("movies.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%d,%f\n", movies[i].title, movies[i].director, movies[i].year, movies[i].rating);
    }
    fclose(file);
    printf("Movies saved to file successfully!\n");
}

void loadMoviesFromFile(Movie *movies, int *count) {
    FILE *file = fopen("movies.txt", "r");
    if (file == NULL) {
        printf("No saved movies found. Starting fresh.\n");
        return;
    }
    
    while (fscanf(file, "%99[^,],%99[^,],%d,%f\n", movies[*count].title, movies[*count].director,
                  &movies[*count].year, &movies[*count].rating) == 4) {
        (*count)++;
        if (*count >= MAX_MOVIES) break; // Prevent overflow
    }
    fclose(file);
    printf("Movies loaded from file successfully!\n");
}