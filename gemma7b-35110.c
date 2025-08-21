//Gemma-7B DATASET v1.0 Category: Movie Rating System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

struct MovieRating {
    char title[50];
    int year;
    float rating;
    char genre[20];
};

int main() {
    struct MovieRating movie1;

    strcpy(movie1.title, "The Shawshank Redemption");
    movie1.year = 1994;
    movie1.rating = 9.3;
    strcpy(movie1.genre, "Drama");

    struct MovieRating movie2;

    strcpy(movie2.title, "The Godfather Part II");
    movie2.year = 1974;
    movie2.rating = 9.2;
    strcpy(movie2.genre, "Drama");

    struct MovieRating movie3;

    strcpy(movie3.title, "The Dark Knight Rises");
    movie3.year = 2008;
    movie3.rating = 8.5;
    strcpy(movie3.genre, "Action");

    struct MovieRating movie4;

    strcpy(movie4.title, "The Matrix Reloaded");
    movie4.year = 2003;
    movie4.rating = 8.3;
    strcpy(movie4.genre, "Sci-Fi");

    printf("Welcome to the C Movie Rating System!\n");

    printf("Here are your movie ratings:\n");

    printf("Movie 1: %s (%d) - Rating: %.1f, Genre: %s\n", movie1.title, movie1.year, movie1.rating, movie1.genre);

    printf("Movie 2: %s (%d) - Rating: %.1f, Genre: %s\n", movie2.title, movie2.year, movie2.rating, movie2.genre);

    printf("Movie 3: %s (%d) - Rating: %.1f, Genre: %s\n", movie3.title, movie3.year, movie3.rating, movie3.genre);

    printf("Movie 4: %s (%d) - Rating: %.1f, Genre: %s\n", movie4.title, movie4.year, movie4.rating, movie4.genre);

    return 0;
}