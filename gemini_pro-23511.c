//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Structure to store movie rating data
typedef struct MovieRating {
    char *title;
    int rating;
} MovieRating;

// Function to compare two movie ratings by rating
int compareMovieRatings(const void *a, const void *b) {
    const MovieRating *mr1 = (const MovieRating *)a;
    const MovieRating *mr2 = (const MovieRating *)b;

    return mr1->rating - mr2->rating;
}

// Function to print a movie rating
void printMovieRating(MovieRating *mr) {
    printf("%s: %d\n", mr->title, mr->rating);
}

// Main function
int main() {
    // Create an array of movie ratings
    MovieRating movies[] = {
        {"The Shawshank Redemption", 9.3},
        {"The Godfather", 9.2},
        {"The Dark Knight", 9.0},
        {"12 Angry Men", 9.0},
        {"Schindler's List", 9.0},
        {"The Lord of the Rings: The Return of the King", 8.9},
        {"Pulp Fiction", 8.9},
        {"The Good, the Bad and the Ugly", 8.8},
        {"The Matrix", 8.7},
        {"Star Wars: Episode V - The Empire Strikes Back", 8.7}
    };

    // Get the number of movies
    int numMovies = sizeof(movies) / sizeof(movies[0]);

    // Sort the movies by rating
    qsort(movies, numMovies, sizeof(MovieRating), compareMovieRatings);

    // Print the sorted movies
    printf("Top 10 Movies:\n");
    for (int i = 0; i < 10; i++) {
        printMovieRating(&movies[i]);
    }

    return 0;
}