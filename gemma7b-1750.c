//Gemma-7B DATASET v1.0 Category: Movie Rating System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Movie {
    char title[50];
    char genre[50];
    int year;
    float rating;
} Movie;

int main() {
    Movie movies[10] = {
        {"The Shawshank Redemption", "Drama", 1994, 9.3},
        {"The Godfather", "Crime", 1972, 9.2},
        {"The Dark Knight Rises", "Action", 2008, 8.8},
        {"The Matrix Reloaded", "Action", 2003, 8.6},
        {"Spider-Man: Homecoming", "Action", 2017, 8.4},
        {"Back to the Future", "Sci-Fi", 1985, 8.3},
        {"The Matrix", "Sci-Fi", 1999, 8.1},
        {"Avengers: Endgame", "Action", 2019, 8.0},
        {"The Matrix Reloaded", "Action", 2003, 8.0},
        {"The Lord of the Rings: The Fellowship of the Ring", "Fantasy", 2001, 8.8}
    };

    // Create a unique C Movie Rating System
    int movie_rating_system(Movie movie) {
        int rating = movie.rating;
        char letter_grade = 'F';

        if (rating >= 9) {
            letter_grade = 'A';
        } else if (rating >= 8) {
            letter_grade = 'B';
        } else if (rating >= 7) {
            letter_grade = 'C';
        } else if (rating >= 6) {
            letter_grade = 'D';
        }

        return letter_grade;
    }

    // Print movie information and letter grade
    for (int i = 0; i < 10; i++) {
        Movie movie = movies[i];
        printf("Title: %s\n", movie.title);
        printf("Genre: %s\n", movie.genre);
        printf("Year: %d\n", movie.year);
        printf("Rating: %.1f\n", movie.rating);
        printf("Letter Grade: %c\n", movie_rating_system(movie));
        printf("\n");
    }

    return 0;
}