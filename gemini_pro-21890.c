//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Define the movie rating system
enum rating {G, PG, PG13, R, NC17};

// Define the movie struct
struct movie {
    char *title;
    enum rating rating;
    int year;
};

// Create a function to print the movie rating
void print_rating(enum rating rating) {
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

// Create a function to compare two movies by rating
int compare_movies(const void *a, const void *b) {
    const struct movie *movie1 = (const struct movie *)a;
    const struct movie *movie2 = (const struct movie *)b;

    return movie1->rating - movie2->rating;
}

// Create a function to print a list of movies
void print_movies(struct movie *movies, int num_movies) {
    for (int i = 0; i < num_movies; i++) {
        printf("%s (%d) - ", movies[i].title, movies[i].year);
        print_rating(movies[i].rating);
        printf("\n");
    }
}

// Main function
int main() {
    // Create an array of movies
    struct movie movies[] = {
        {"The Shawshank Redemption", PG13, 1994},
        {"The Godfather", R, 1972},
        {"The Dark Knight", PG13, 2008},
        {"12 Angry Men", PG, 1957},
        {"Schindler's List", R, 1993},
        {"Pulp Fiction", R, 1994},
        {"The Lord of the Rings: The Return of the King", PG13, 2003},
        {"The Matrix", R, 1999},
        {"Fight Club", R, 1999},
        {"The Godfather Part II", R, 1974},
    };

    // Sort the movies by rating
    qsort(movies, 10, sizeof(struct movie), compare_movies);

    // Print the list of movies
    print_movies(movies, 10);

    return 0;
}