//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Struct to store movie information
typedef struct {
    char title[100];
    char genre[50];
    float rating;
} Movie;

// Function to calculate the PRS score for a movie
float calculate_prs_score(float user_rating, float avg_rating, float num_ratings) {
    const float k1 = 0.5;
    const float k2 = 1.5;

    return pow(user_rating, k1) * (1 - pow(avg_rating / num_ratings, k2));
}

// Function to add a new movie rating
void add_rating(Movie* movie, float user_rating) {
    movie->rating += user_rating;
}

// Function to get the average rating for a movie
float get_average_rating(Movie* movie, int num_ratings) {
    return movie->rating / num_ratings;
}

// Function to initialize a new movie with given title, genre, and initial rating of 0
void initialize_movie(Movie* movie, char* title, char* genre) {
    strcpy(movie->title, title);
    strcpy(movie->genre, genre);
    movie->rating = 0;
}

// Function to print movie details and PRS score
void print_movie_details_and_prs_score(Movie movie) {
    printf("Movie Title: %s\n", movie.title);
    printf("Genre: %s\n", movie.genre);
    printf("Number of Ratings: %d\n", (int)ceil(movie.rating / 1.0));
    float avg_rating = get_average_rating(&movie, (int)ceil(movie.rating / 1.0));
    float prs_score = calculate_prs_score(avg_rating, avg_rating, (float)ceil(movie.rating / 1.0));
    printf("PRS Score: %.2f\n", prs_score);
}

int main() {
    const int num_movies = 3;
    Movie movies[num_movies];

    // Initialize movies with given title, genre, and initial rating of 0
    initialize_movie(&movies[0], "Inception", "Sci-Fi, Thriller");
    initialize_movie(&movies[1], "The Shawshank Redemption", "Drama");
    initialize_movie(&movies[2], "The Godfather", "Crime, Drama");

    // Add user ratings for movies
    add_rating(&movies[0], 8.5);
    add_rating(&movies[0], 9.2);
    add_rating(&movies[1], 9.3);
    add_rating(&movies[1], 9.1);
    add_rating(&movies[1], 9.0);
    add_rating(&movies[2], 9.2);
    add_rating(&movies[2], 9.5);
    add_rating(&movies[2], 9.1);

    // Print movie details and PRS scores
    for (int i = 0; i < num_movies; i++) {
        print_movie_details_and_prs_score(movies[i]);
        printf("\n");
    }

    return 0;
}