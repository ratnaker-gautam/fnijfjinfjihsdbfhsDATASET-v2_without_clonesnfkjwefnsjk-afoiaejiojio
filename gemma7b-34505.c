//Gemma-7B DATASET v1.0 Category: Movie Rating System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Movie {
    char title[256];
    int year;
    double rating;
    char genre[256];
} Movie;

int main() {
    Movie movies[10] = {
        {"The Shawshank Redemption", 1994, 9.3, "Drama"},
        {"The Godfather", 1972, 9.2, "Drama"},
        {"The Dark Knight", 2008, 9.0, "Action"},
        {"The Matrix Reloaded", 2003, 8.7, "Science Fiction"},
        {"The Lord of the Flies", 1954, 8.6, "Drama"},
        {"Back to the Future", 1985, 8.5, "Science Fiction"},
        {"Spider-Man", 2002, 8.4, "Action"},
        {"The Matrix", 1999, 8.3, "Science Fiction"},
        {"Batman Begins", 2005, 8.2, "Action"},
        {"The Matrix Revolutions", 2003, 8.1, "Science Fiction"}
    };

    // Create a unique movie rating system
    int rating_system(Movie movie) {
        int rating = movie.rating;
        char letter_grade;

        if (rating >= 9) {
            letter_grade = 'A';
        } else if (rating >= 8) {
            letter_grade = 'B';
        } else if (rating >= 7) {
            letter_grade = 'C';
        } else if (rating >= 6) {
            letter_grade = 'D';
        } else {
            letter_grade = 'F';
        }

        return letter_grade;
    }

    // Print the movie ratings
    for (int i = 0; i < 10; i++) {
        printf("%s: %.1f - %c\n", movies[i].title, movies[i].rating, rating_system(movies[i]));
    }

    return 0;
}