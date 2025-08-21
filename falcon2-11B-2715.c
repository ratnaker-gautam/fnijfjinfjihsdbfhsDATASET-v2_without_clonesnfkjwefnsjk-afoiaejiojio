//Falcon2-11B DATASET v1.0 Category: Movie Rating System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for movie rating
typedef struct movie_rating_s {
    char *title;
    int rating;
    char *genre;
    char *director;
    char *description;
} movie_rating_t;

// Function to print movie rating
void print_movie_rating(movie_rating_t *rating) {
    printf("Movie Title: %s\n", rating->title);
    printf("Rating: %d\n", rating->rating);
    printf("Genre: %s\n", rating->genre);
    printf("Director: %s\n", rating->director);
    printf("Description: %s\n", rating->description);
}

int main() {
    // Create an array of movie ratings
    movie_rating_t ratings[5];

    // Populate the array with movie ratings
    ratings[0].title = "Movie1";
    ratings[0].rating = 9;
    ratings[0].genre = "Action";
    ratings[0].director = "John Smith";
    ratings[0].description = "A thrilling action movie.";

    ratings[1].title = "Movie2";
    ratings[1].rating = 8;
    ratings[1].genre = "Drama";
    ratings[1].director = "Jane Doe";
    ratings[1].description = "A touching drama.";

    ratings[2].title = "Movie3";
    ratings[2].rating = 7;
    ratings[2].genre = "Comedy";
    ratings[2].director = "John Smith";
    ratings[2].description = "A hilarious comedy.";

    ratings[3].title = "Movie4";
    ratings[3].rating = 6;
    ratings[3].genre = "Horror";
    ratings[3].director = "Jane Doe";
    ratings[3].description = "A spine-chilling horror.";

    ratings[4].title = "Movie5";
    ratings[4].rating = 5;
    ratings[4].genre = "Sci-Fi";
    ratings[4].director = "John Smith";
    ratings[4].description = "An epic sci-fi adventure.";

    // Print all movie ratings
    for (int i = 0; i < 5; i++) {
        print_movie_rating(&ratings[i]);
    }

    return 0;
}