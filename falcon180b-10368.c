//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Movie structure
typedef struct {
    char title[100];
    char director[50];
    int year;
    char genre[50];
    float rating;
} Movie;

// Function to add a movie to the list
void addMovie(Movie *movies, int numMovies, char *title, char *director, int year, char *genre, float rating) {
    strcpy(movies[numMovies].title, title);
    strcpy(movies[numMovies].director, director);
    movies[numMovies].year = year;
    strcpy(movies[numMovies].genre, genre);
    movies[numMovies].rating = rating;
}

// Function to display the movie list
void displayMovies(Movie *movies, int numMovies) {
    for (int i = 0; i < numMovies; i++) {
        printf("Title: %s\n", movies[i].title);
        printf("Director: %s\n", movies[i].director);
        printf("Year: %d\n", movies[i].year);
        printf("Genre: %s\n", movies[i].genre);
        printf("Rating: %.2f\n\n", movies[i].rating);
    }
}

// Function to search for a movie by title
int searchMovie(Movie *movies, int numMovies, char *title) {
    for (int i = 0; i < numMovies; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to rate a movie
void rateMovie(Movie *movies, int numMovies, int index, float rating) {
    movies[index].rating = rating;
}

int main() {
    int numMovies = 0;
    Movie movies[100];

    // Add movies
    addMovie(movies, numMovies, "The Shawshank Redemption", "Frank Darabont", 1994, "Drama", 9.2);
    addMovie(movies, numMovies, "The Godfather", "Francis Ford Coppola", 1972, "Crime", 9.0);
    addMovie(movies, numMovies, "Pulp Fiction", "Quentin Tarantino", 1994, "Crime", 8.9);
    addMovie(movies, numMovies, "The Dark Knight", "Christopher Nolan", 2008, "Action", 8.5);

    // Display movie list
    displayMovies(movies, numMovies);

    // Search for a movie
    int index = searchMovie(movies, numMovies, "The Dark Knight");
    if (index!= -1) {
        printf("Found movie: The Dark Knight\n");
        rateMovie(movies, numMovies, index, 9.0);
        displayMovies(movies, numMovies);
    } else {
        printf("Movie not found.\n");
    }

    return 0;
}