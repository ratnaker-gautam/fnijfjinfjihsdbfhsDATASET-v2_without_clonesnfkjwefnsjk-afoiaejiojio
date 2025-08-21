//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOVIE_TITLE_LENGTH 100
#define MAX_NUM_OF_GENRES 10
#define MAX_GENRE_LENGTH 20

// struct to hold movie information
typedef struct {
    char title[MAX_MOVIE_TITLE_LENGTH];
    int num_of_genres;
    char genres[MAX_NUM_OF_GENRES][MAX_GENRE_LENGTH];
    int rating;
} Movie;

// function to read in movie information
void read_movie(Movie *movie) {
    printf("Enter movie title: ");
    scanf("%s", movie->title);

    printf("Enter number of genres: ");
    scanf("%d", &movie->num_of_genres);

    for (int i = 0; i < movie->num_of_genres; i++) {
        printf("Enter genre %d: ", i+1);
        scanf("%s", movie->genres[i]);
    }

    printf("Enter movie rating: ");
    scanf("%d", &movie->rating);
}

// function to display movie information
void display_movie(Movie movie) {
    printf("Title: %s\n", movie.title);
    printf("Number of genres: %d\n", movie.num_of_genres);

    for (int i = 0; i < movie.num_of_genres; i++) {
        printf("Genre %d: %s\n", i+1, movie.genres[i]);
    }

    printf("Rating: %d\n", movie.rating);
}

// function to calculate average rating
double calculate_average_rating(Movie *movies, int num_of_movies) {
    int total_rating = 0;

    for (int i = 0; i < num_of_movies; i++) {
        total_rating += movies[i].rating;
    }

    return (double) total_rating / num_of_movies;
}

// main function
int main() {
    int num_of_movies;
    printf("Enter number of movies: ");
    scanf("%d", &num_of_movies);

    Movie movies[num_of_movies];

    for (int i = 0; i < num_of_movies; i++) {
        read_movie(&movies[i]);
    }

    printf("Average rating: %.2f\n", calculate_average_rating(movies, num_of_movies));

    return 0;
}