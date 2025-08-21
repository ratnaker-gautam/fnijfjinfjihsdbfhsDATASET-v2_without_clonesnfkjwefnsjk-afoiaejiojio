//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the movie rating system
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

// Define the function to get the movie rating
Rating getMovieRating(const char *title) {
    // Initialize the rating to G
    Rating rating = G;

    // Check if the title is valid
    if (title == NULL || strlen(title) == 0) {
        return rating;
    }

    // Check if the title contains any of the following words:
    // - sex
    // - violence
    // - drugs
    // - nudity
    // - profanity
    if (strstr(title, "sex") != NULL ||
        strstr(title, "violence") != NULL ||
        strstr(title, "drugs") != NULL ||
        strstr(title, "nudity") != NULL ||
        strstr(title, "profanity") != NULL) {
        // Set the rating to R
        rating = R;
    }

    // Check if the title contains any of the following words:
    // - mild violence
    // - mild profanity
    // - mild nudity
    if (strstr(title, "mild violence") != NULL ||
        strstr(title, "mild profanity") != NULL ||
        strstr(title, "mild nudity") != NULL) {
        // Set the rating to PG13
        rating = PG13;
    }

    // Check if the title contains any of the following words:
    // - parental guidance suggested
    // - some adult themes
    if (strstr(title, "parental guidance suggested") != NULL ||
        strstr(title, "some adult themes") != NULL) {
        // Set the rating to PG
        rating = PG;
    }

    // Return the rating
    return rating;
}

// Define the main function
int main() {
    // Initialize the movie array
    Movie movies[] = {
        { "The Shawshank Redemption", R },
        { "The Godfather", R },
        { "The Dark Knight", PG13 },
        { "12 Angry Men", G },
        { "Schindler's List", R },
        { "Pulp Fiction", R },
        { "The Lord of the Rings: The Return of the King", PG13 },
        { "The Matrix", R },
        { "Star Wars: Episode V - The Empire Strikes Back", PG },
        { "The Silence of the Lambs", R }
    };

    // Get the number of movies
    int numMovies = sizeof(movies) / sizeof(Movie);

    // Print the movie ratings
    for (int i = 0; i < numMovies; i++) {
        printf("%s: %s\n", movies[i].title, movies[i].rating == G ? "G" : movies[i].rating == PG ? "PG" : movies[i].rating == PG13 ? "PG13" : movies[i].rating == R ? "R" : "NC17");
    }

    return 0;
}