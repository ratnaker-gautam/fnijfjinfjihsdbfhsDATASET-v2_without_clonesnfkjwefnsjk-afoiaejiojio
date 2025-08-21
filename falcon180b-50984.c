//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RATINGS 10
#define MAX_RATING_VALUE 5

// Movie data structure
typedef struct {
    char title[50];
    int ratings[MAX_RATINGS];
    int num_ratings;
} Movie;

// Function to initialize a movie with default ratings
void init_movie(Movie* movie) {
    strcpy(movie->title, "");
    for (int i = 0; i < MAX_RATINGS; i++) {
        movie->ratings[i] = 0;
    }
    movie->num_ratings = 0;
}

// Function to add a rating to a movie
void add_rating(Movie* movie, int rating) {
    if (movie->num_ratings >= MAX_RATINGS) {
        printf("Error: Maximum number of ratings exceeded.\n");
        return;
    }
    movie->ratings[movie->num_ratings] = rating;
    movie->num_ratings++;
}

// Function to calculate the average rating of a movie
double get_average_rating(Movie* movie) {
    int sum = 0;
    for (int i = 0; i < movie->num_ratings; i++) {
        sum += movie->ratings[i];
    }
    return (double) sum / movie->num_ratings;
}

// Function to print a movie's details
void print_movie(Movie* movie) {
    printf("Title: %s\n", movie->title);
    printf("Average rating: %.1f\n", get_average_rating(movie));
}

// Function to get a movie rating from the user
int get_rating() {
    int rating;
    while (1) {
        printf("Enter rating (1 to 5): ");
        if (scanf("%d", &rating)!= 1 || rating < 1 || rating > 5) {
            printf("Invalid input. Please enter a number between 1 and 5.\n");
        } else {
            break;
        }
    }
    return rating;
}

// Main function
int main() {
    Movie movie;
    init_movie(&movie);

    while (1) {
        printf("\nEnter 1 to add a rating, 2 to print movie details, or 0 to exit:\n");
        int choice;
        if (scanf("%d", &choice)!= 1 || choice < 0 || choice > 2) {
            printf("Invalid input. Please enter a number between 0 and 2.\n");
        } else {
            switch (choice) {
                case 0:
                    exit(0);
                case 1:
                    int rating = get_rating();
                    add_rating(&movie, rating);
                    break;
                case 2:
                    print_movie(&movie);
                    break;
            }
        }
    }

    return 0;
}