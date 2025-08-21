//Falcon2-11B DATASET v1.0 Category: Movie Rating System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to store movie ratings
struct movie_rating {
    char title[100];
    int rating;
};

// Array to store movie ratings
struct movie_rating ratings[100];
int num_ratings = 0;

// Function to add a new rating
void add_rating(char title[], int rating) {
    struct movie_rating new_rating;
    strcpy(new_rating.title, title);
    new_rating.rating = rating;
    ratings[num_ratings] = new_rating;
    num_ratings++;
}

// Function to calculate the average rating
double calc_average_rating() {
    int sum = 0;
    for (int i = 0; i < num_ratings; i++) {
        sum += ratings[i].rating;
    }
    return (double) sum / num_ratings;
}

// Function to display the ratings sorted by rating
void display_ratings_sorted_by_rating() {
    int i;
    for (i = 0; i < num_ratings; i++) {
        printf("%d. %s - %d\n", i + 1, ratings[i].title, ratings[i].rating);
    }
}

// Function to display the ratings sorted by movie title
void display_ratings_sorted_by_title() {
    int i;
    for (i = 0; i < num_ratings; i++) {
        printf("%d. %s - %d\n", i + 1, ratings[i].title, ratings[i].rating);
    }
}

int main() {
    add_rating("The Shawshank Redemption", 9.3);
    add_rating("The Godfather", 9.2);
    add_rating("The Dark Knight", 9.0);
    add_rating("Pulp Fiction", 8.9);
    add_rating("Fight Club", 8.7);

    printf("Average rating: %.2f\n", calc_average_rating());

    display_ratings_sorted_by_rating();
    display_ratings_sorted_by_title();

    return 0;
}