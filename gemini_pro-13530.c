//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: synchronous
#include <stdio.h>

// Define the movie rating system
enum Rating {
    G,
    PG,
    PG13,
    R,
    NC17
};

// Define the movie struct
struct Movie {
    char title[50];
    enum Rating rating;
    int year;
};

// Create an array of movies
struct Movie movies[] = {
    {"The Shawshank Redemption", R, 1994},
    {"The Godfather", R, 1972},
    {"The Dark Knight", PG13, 2008},
    {"12 Angry Men", PG, 1957},
    {"Schindler's List", R, 1993},
    {"Pulp Fiction", R, 1994},
    {"Forrest Gump", PG13, 1994},
    {"The Matrix", R, 1999},
    {"Saving Private Ryan", R, 1998},
    {"The Lord of the Rings: The Return of the King", PG13, 2003}
};

// Get the number of movies in the array
int num_movies = sizeof(movies) / sizeof(movies[0]);

// Print the movie ratings
void print_movie_ratings() {
    for (int i = 0; i < num_movies; i++) {
        printf("%s: %d\n", movies[i].title, movies[i].rating);
    }
}

// Get the average rating of the movies
double get_average_rating() {
    double total_rating = 0;
    for (int i = 0; i < num_movies; i++) {
        total_rating += movies[i].rating;
    }
    return total_rating / num_movies;
}

// Get the most common rating of the movies
enum Rating get_most_common_rating() {
    int ratings[5] = {0};
    for (int i = 0; i < num_movies; i++) {
        ratings[movies[i].rating]++;
    }
    int max_rating = 0;
    enum Rating most_common_rating = G;
    for (int i = 0; i < 5; i++) {
        if (ratings[i] > max_rating) {
            max_rating = ratings[i];
            most_common_rating = i;
        }
    }
    return most_common_rating;
}

// Main function
int main() {
    // Print the movie ratings
    print_movie_ratings();

    // Get the average rating of the movies
    double average_rating = get_average_rating();
    printf("Average rating: %.2f\n", average_rating);

    // Get the most common rating of the movies
    enum Rating most_common_rating = get_most_common_rating();
    printf("Most common rating: %d\n", most_common_rating);

    return 0;
}