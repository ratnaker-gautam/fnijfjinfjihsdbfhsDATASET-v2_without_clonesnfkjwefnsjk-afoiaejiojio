//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Custom movie rating system with user-defined criteria
// This system takes into account various factors such as plot, acting, cinematography, and originality.

// Structure to store movie details
typedef struct {
    char title[50];
    int year;
    char genre[20];
    float plotRating;
    float actingRating;
    float cinematographyRating;
    float originalityRating;
    float overallRating;
} Movie;

// Function to calculate the overall rating of a movie
float calculateOverallRating(Movie movie) {
    // Calculate the average of the individual ratings
    float averageRating = (movie.plotRating + movie.actingRating + movie.cinematographyRating + movie.originalityRating) / 4;

    // Apply a weight to each of the individual ratings based on its importance
    float plotWeight = 0.4;
    float actingWeight = 0.3;
    float cinematographyWeight = 0.2;
    float originalityWeight = 0.1;

    // Calculate the weighted overall rating
    movie.overallRating = (plotWeight * movie.plotRating) + (actingWeight * movie.actingRating) + (cinematographyWeight * movie.cinematographyRating) + (originalityWeight * movie.originalityRating);

    return movie.overallRating;
}

// Function to print the movie details and its rating
void printMovieDetails(Movie movie) {
    printf("-----------------------------------------------------\n");
    printf("Title: %s\n", movie.title);
    printf("Year: %d\n", movie.year);
    printf("Genre: %s\n", movie.genre);
    printf("Plot Rating: %.2f\n", movie.plotRating);
    printf("Acting Rating: %.2f\n", movie.actingRating);
    printf("Cinematography Rating: %.2f\n", movie.cinematographyRating);
    printf("Originality Rating: %.2f\n", movie.originalityRating);
    printf("Overall Rating: %.2f\n", movie.overallRating);
    printf("-----------------------------------------------------\n");
}

int main() {
    // Initialize an array of movies
    Movie movies[] = {
        {"The Godfather", 1972, "Crime", 9.5, 9.0, 9.0, 9.5},
        {"The Dark Knight", 2008, "Action", 9.0, 9.0, 9.5, 9.0},
        {"12 Angry Men", 1957, "Drama", 9.0, 9.5, 8.5, 9.0},
        {"Schindler's List", 1993, "Historical Drama", 9.8, 9.5, 9.5, 9.5},
        {"The Shawshank Redemption", 1994, "Drama", 9.3, 9.5, 9.0, 9.0}
    };

    // Calculate the overall rating for each movie
    for (int i = 0; i < 5; i++) {
        movies[i].overallRating = calculateOverallRating(movies[i]);
    }

    // Print the details of each movie and its rating
    for (int i = 0; i < 5; i++) {
        printMovieDetails(movies[i]);
    }

    return 0;
}