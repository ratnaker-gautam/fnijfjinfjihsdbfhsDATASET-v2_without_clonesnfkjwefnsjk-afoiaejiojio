//Code Llama-13B DATASET v1.0 Category: Movie Rating System ; Style: innovative
/*
 * Movie Rating System
 * Developed by: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <string.h>

// Structure to store movie details
struct Movie {
    char title[50];
    int rating;
};

// Function to display movie details
void displayMovie(struct Movie movie) {
    printf("Movie Title: %s\n", movie.title);
    printf("Rating: %d\n", movie.rating);
}

// Function to sort movies based on rating
void sortMovies(struct Movie movies[], int numMovies) {
    for (int i = 0; i < numMovies - 1; i++) {
        for (int j = i + 1; j < numMovies; j++) {
            if (movies[i].rating < movies[j].rating) {
                struct Movie temp = movies[i];
                movies[i] = movies[j];
                movies[j] = temp;
            }
        }
    }
}

// Function to find the highest rated movie
struct Movie findHighestRatedMovie(struct Movie movies[], int numMovies) {
    int highestRating = 0;
    int highestRatedMovieIndex = -1;
    for (int i = 0; i < numMovies; i++) {
        if (movies[i].rating > highestRating) {
            highestRating = movies[i].rating;
            highestRatedMovieIndex = i;
        }
    }
    return movies[highestRatedMovieIndex];
}

int main() {
    // Array of movies
    struct Movie movies[3] = {
        {"The Shawshank Redemption", 9},
        {"The Godfather", 9},
        {"The Dark Knight", 8}
    };

    // Display movies
    for (int i = 0; i < 3; i++) {
        displayMovie(movies[i]);
    }

    // Sort movies based on rating
    sortMovies(movies, 3);

    // Display movies after sorting
    for (int i = 0; i < 3; i++) {
        displayMovie(movies[i]);
    }

    // Find the highest rated movie
    struct Movie highestRatedMovie = findHighestRatedMovie(movies, 3);
    printf("Highest rated movie: ");
    displayMovie(highestRatedMovie);

    return 0;
}