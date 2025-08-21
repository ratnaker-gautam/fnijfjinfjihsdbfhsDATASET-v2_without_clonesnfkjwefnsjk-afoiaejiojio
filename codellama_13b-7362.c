//Code Llama-13B DATASET v1.0 Category: Movie Rating System ; Style: visionary
// A unique C Movie Rating System example program in a visionary style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for a movie rating
typedef struct {
    char title[50];
    int rating;
} Movie;

// Define an array of movies
Movie movies[5] = {
    {"The Shawshank Redemption", 9},
    {"The Godfather", 9},
    {"The Dark Knight", 9},
    {"12 Angry Men", 8},
    {"Schindler's List", 8}
};

// Define a function to print a movie rating
void print_movie_rating(Movie movie) {
    printf("%s - %d/10\n", movie.title, movie.rating);
}

// Define a function to sort movies by rating
void sort_movies_by_rating(Movie movies[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (movies[i].rating < movies[j].rating) {
                temp = movies[i].rating;
                movies[i].rating = movies[j].rating;
                movies[j].rating = temp;
            }
        }
    }
}

// Define a function to print all movies by rating
void print_movies_by_rating(Movie movies[], int n) {
    int i;
    printf("Movies by rating:\n");
    for (i = 0; i < n; i++) {
        print_movie_rating(movies[i]);
    }
}

// Define a function to print top rated movies
void print_top_rated_movies(Movie movies[], int n, int k) {
    int i;
    printf("Top %d rated movies:\n", k);
    for (i = 0; i < k; i++) {
        print_movie_rating(movies[i]);
    }
}

int main() {
    int n = sizeof(movies) / sizeof(Movie);
    sort_movies_by_rating(movies, n);
    print_movies_by_rating(movies, n);
    print_top_rated_movies(movies, n, 3);
    return 0;
}