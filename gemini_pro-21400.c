//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Define the ratings structure
typedef struct {
    char name[20];
    int age;
    char gender;
    char favorite_movie[50];
    int rating;
} rating_t;

// Define the function to print the ratings
void print_ratings(rating_t *ratings, int num_ratings) {
    for (int i = 0; i < num_ratings; i++) {
        printf("%s: %d years old, %c\n", ratings[i].name, ratings[i].age, ratings[i].gender);
        printf("Favorite movie: %s\n", ratings[i].favorite_movie);
        printf("Rating: %d\n\n", ratings[i].rating);
    }
}

// Define the function to sort the ratings by name
void sort_ratings(rating_t *ratings, int num_ratings) {
    for (int i = 0; i < num_ratings - 1; i++) {
        for (int j = i + 1; j < num_ratings; j++) {
            if (strcmp(ratings[i].name, ratings[j].name) > 0) {
                rating_t temp = ratings[i];
                ratings[i] = ratings[j];
                ratings[j] = temp;
            }
        }
    }
}

// Define the function to get the average rating
int get_average_rating(rating_t *ratings, int num_ratings) {
    int total = 0;

    for (int i = 0; i < num_ratings; i++) {
        total += ratings[i].rating;
    }

    return total / num_ratings;
}

// Define the main function
int main() {
    // Create an array of ratings
    rating_t ratings[] = {
        {"Alice", 20, 'F', "The Shawshank Redemption", 5},
        {"Bob", 25, 'M', "The Godfather", 5},
        {"Charlie", 30, 'M', "The Dark Knight", 5},
        {"Dave", 35, 'M', "The Lord of the Rings: The Return of the King", 5},
        {"Eve", 40, 'F', "The Silence of the Lambs", 5}
    };

    // Sort the ratings by name
    sort_ratings(ratings, sizeof(ratings) / sizeof(rating_t));

    // Print the ratings
    print_ratings(ratings, sizeof(ratings) / sizeof(rating_t));

    // Get the average rating
    int average_rating = get_average_rating(ratings, sizeof(ratings) / sizeof(rating_t));

    // Print the average rating
    printf("The average rating is: %d\n", average_rating);

    return 0;
}