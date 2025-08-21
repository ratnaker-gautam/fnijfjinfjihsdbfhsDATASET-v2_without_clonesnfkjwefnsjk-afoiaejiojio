//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: lively
#include <stdio.h>

// Define the movie rating system
typedef enum {
    G,
    PG,
    PG13,
    R,
    NC17
} Rating;

// Define the movie structure
typedef struct {
    char *title;
    Rating rating;
    int year;
} Movie;

// Create a function to print the movie rating
void printRating(Rating rating) {
    switch (rating) {
        case G:
            printf("G - General Audiences");
            break;
        case PG:
            printf("PG - Parental Guidance Suggested");
            break;
        case PG13:
            printf("PG-13 - Parents Strongly Cautioned");
            break;
        case R:
            printf("R - Restricted");
            break;
        case NC17:
            printf("NC-17 - No One 17 and Under Admitted");
            break;
    }
}

// Create a function to print the movie information
void printMovie(Movie movie) {
    printf("Title: %s\n", movie.title);
    printRating(movie.rating);
    printf("Year: %d\n", movie.year);
}

// Create a main function
int main() {
    // Create a few movies
    Movie movies[] = {
        {"The Shawshank Redemption", R, 1994},
        {"The Godfather", R, 1972},
        {"The Dark Knight", PG13, 2008},
        {"Schindler's List", R, 1993},
        {"Pulp Fiction", R, 1994}
    };

    // Print the movie information
    for (int i = 0; i < sizeof(movies) / sizeof(Movie); i++) {
        printMovie(movies[i]);
        printf("\n");
    }

    return 0;
}