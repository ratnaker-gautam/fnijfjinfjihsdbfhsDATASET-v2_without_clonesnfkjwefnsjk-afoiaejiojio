//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: active
#include <stdio.h>
#include <stdlib.h>

// Define the movie rating system
enum rating { G, PG, PG13, R, NC17 };

// Define the movie genres
enum genre { Action, Adventure, Comedy, Drama, Horror, Romance, SciFi };

// Define the movie struct
struct movie {
    char *title;
    enum rating rating;
    enum genre genre;
    int year;
};

// Define the function to print the movie rating system
void print_rating_system() {
    printf("Movie Rating System:\n");
    printf("G: General Audiences\n");
    printf("PG: Parental Guidance Suggested\n");
    printf("PG13: Parents Strongly Cautioned\n");
    printf("R: Restricted\n");
    printf("NC17: No One 17 and Under Admitted\n");
}

// Define the function to print the movie genres
void print_genres() {
    printf("Movie Genres:\n");
    printf("Action: Action-packed movies with lots of fighting and explosions.\n");
    printf("Adventure: Movies with lots of action and adventure, often involving travel to exotic locations.\n");
    printf("Comedy: Movies that make you laugh.\n");
    printf("Drama: Movies that are serious and often deal with difficult issues.\n");
    printf("Horror: Movies that are designed to scare you.\n");
    printf("Romance: Movies about love and relationships.\n");
    printf("SciFi: Movies that are set in the future or in space.\n");
}

// Define the function to print the movie details
void print_movie(struct movie *movie) {
    printf("Title: %s\n", movie->title);
    printf("Rating: %d\n", movie->rating);
    printf("Genre: %d\n", movie->genre);
    printf("Year: %d\n\n", movie->year);
}

// Define the main function
int main() {
    // Create an array of movies
    struct movie movies[] = {
        {"The Shawshank Redemption", PG13, Drama, 1994},
        {"The Godfather", R, Drama, 1972},
        {"The Dark Knight", PG13, Action, 2008},
        {"The Lord of the Rings: The Return of the King", PG13, Adventure, 2003},
        {"Toy Story 3", G, Adventure, 2010},
        {"The Avengers", PG13, Action, 2012},
        {"The Conjuring", R, Horror, 2013},
        {"The Wolf of Wall Street", R, Drama, 2013},
        {"Interstellar", PG13, SciFi, 2014},
        {"The Martian", PG13, SciFi, 2015},
    };

    // Print the movie rating system
    print_rating_system();

    // Print the movie genres
    print_genres();

    // Print the movie details
    for (int i = 0; i < 10; i++) {
        print_movie(&movies[i]);
    }

    return 0;
}