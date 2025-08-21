//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define movie rating categories
typedef enum {
    G,
    PG,
    PG13,
    R,
    NC17
} rating;

// Define movie struct
typedef struct {
    char *title;
    char *genre;
    rating rating;
} movie;

// Define array of movies
movie movies[] = {
    {"The Shawshank Redemption", "Drama", PG13},
    {"The Godfather", "Crime", R},
    {"The Dark Knight", "Action", PG13},
    {"12 Angry Men", "Drama", PG},
    {"Schindler's List", "Drama", R},
    {"Pulp Fiction", "Crime", R},
    {"The Lord of the Rings: The Return of the King", "Fantasy", PG13},
    {"The Matrix", "Action", R},
    {"Star Wars: Episode V - The Empire Strikes Back", "Action", PG},
    {"The Silence of the Lambs", "Thriller", R}
};

// Print movie information
void print_movie(movie *m) {
    printf("%s (%s, %s)\n", m->title, m->genre, m->rating == G ? "G" : m->rating == PG ? "PG" : m->rating == PG13 ? "PG-13" : m->rating == R ? "R" : "NC-17");
}

// Compare two movies by rating
int compare_movies(const void *a, const void *b) {
    movie *m1 = (movie *)a;
    movie *m2 = (movie *)b;
    return m1->rating - m2->rating;
}

// Main function
int main() {
    // Print all movies
    printf("All movies:\n");
    for (int i = 0; i < 10; i++) {
        print_movie(&movies[i]);
    }

    // Sort movies by rating
    qsort(movies, 10, sizeof(movie), compare_movies);

    // Print movies sorted by rating
    printf("\nMovies sorted by rating:\n");
    for (int i = 0; i < 10; i++) {
        print_movie(&movies[i]);
    }

    return 0;
}