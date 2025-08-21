//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    int year;
} Movie;

// Define the function to print the movie rating
void print_rating(Rating rating) {
    switch (rating) {
        case G:
            printf("G");
            break;
        case PG:
            printf("PG");
            break;
        case PG13:
            printf("PG-13");
            break;
        case R:
            printf("R");
            break;
        case NC17:
            printf("NC-17");
            break;
    }
}

// Define the function to compare two movies by rating
int compare_movies(const void *a, const void *b) {
    const Movie *movie1 = (const Movie *)a;
    const Movie *movie2 = (const Movie *)b;

    return movie1->rating - movie2->rating;
}

// Define the main function
int main() {
    // Create an array of movies
    Movie movies[] = {
        {"The Shawshank Redemption", R, 1994},
        {"The Godfather", R, 1972},
        {"The Dark Knight", PG13, 2008},
        {"12 Angry Men", PG, 1957},
        {"Schindler's List", R, 1993},
        {"The Lord of the Rings: The Return of the King", PG13, 2003},
        {"Pulp Fiction", R, 1994},
        {"The Matrix", R, 1999},
        {"Fight Club", R, 1999},
        {"The Silence of the Lambs", R, 1991}
    };

    // Sort the movies by rating
    qsort(movies, sizeof(movies) / sizeof(Movie), sizeof(Movie), compare_movies);

    // Print the sorted movies
    for (int i = 0; i < sizeof(movies) / sizeof(Movie); i++) {
        printf("%s (%d) - ", movies[i].title, movies[i].year);
        print_rating(movies[i].rating);
        printf("\n");
    }

    return 0;
}