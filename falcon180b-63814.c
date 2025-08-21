//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE_LENGTH 100
#define MAX_DIRECTOR_LENGTH 50
#define MAX_RATING_LENGTH 10

// Struct for a movie
typedef struct {
    char title[MAX_TITLE_LENGTH];
    char director[MAX_DIRECTOR_LENGTH];
    char rating[MAX_RATING_LENGTH];
} Movie;

// Function to initialize a movie with default values
void init_movie(Movie* movie) {
    strcpy(movie->title, "Unknown");
    strcpy(movie->director, "Unknown");
    strcpy(movie->rating, "Unknown");
}

// Function to print a movie's details
void print_movie(const Movie* movie) {
    printf("Title: %s\n", movie->title);
    printf("Director: %s\n", movie->director);
    printf("Rating: %s\n\n", movie->rating);
}

// Function to get user input for a string with max length
void get_input(char* str, int max_length) {
    printf("Enter %s (max %d characters): ", str, max_length);
    fgets(str, max_length, stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove newline character
}

// Function to validate rating input
int validate_rating(const char* rating) {
    if (strcmp(rating, "G") == 0 ||
        strcmp(rating, "PG") == 0 ||
        strcmp(rating, "PG-13") == 0 ||
        strcmp(rating, "R") == 0 ||
        strcmp(rating, "NC-17") == 0) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    Movie movie;
    init_movie(&movie);

    printf("Welcome to the C Movie Rating System!\n\n");

    get_input(movie.title, MAX_TITLE_LENGTH);
    get_input(movie.director, MAX_DIRECTOR_LENGTH);

    int valid_rating = 0;
    while (!valid_rating) {
        printf("Enter movie rating (G, PG, PG-13, R, NC-17): ");
        get_input(movie.rating, MAX_RATING_LENGTH);
        valid_rating = validate_rating(movie.rating);
        if (!valid_rating) {
            printf("Invalid rating. Please try again.\n");
        }
    }

    printf("\nMovie Details:\n");
    print_movie(&movie);

    return 0;
}