//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: active
// A uniquely active movie rating system that dynamically adjusts ratings based on user feedback

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Initialize movie database
struct Movie {
    char *title;
    int rating;
    int num_ratings;
};

struct Movie movie_database[] = {
    { .title = "The Shawshank Redemption", .rating = 9.3, .num_ratings = 1000000 },
    { .title = "The Godfather", .rating = 9.2, .num_ratings = 500000 },
    { .title = "The Dark Knight", .rating = 9.0, .num_ratings = 2000000 },
    { .title = "12 Angry Men", .rating = 9.0, .num_ratings = 100000 },
    { .title = "Schindler's List", .rating = 8.9, .num_ratings = 1500000 }
};

// Prompt user for input
int get_user_rating() {
    int rating;
    printf("Enter your rating (1-10): ");
    scanf("%d", &rating);
    return rating;
}

// Adjust movie rating based on user feedback
void adjust_rating(struct Movie *movie, int user_rating) {
    // Calculate new average rating
    movie->rating = (movie->rating * movie->num_ratings + user_rating) / (movie->num_ratings + 1);
    movie->num_ratings++;
}

// Display movie ratings
void display_ratings() {
    printf("Movie Ratings:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s: %.1f (%d ratings)\n", movie_database[i].title, movie_database[i].rating, movie_database[i].num_ratings);
    }
}

int main() {
    bool active = true;
    while (active) {
        display_ratings();
        int movie_index;
        printf("Enter the index of the movie you want to rate (0-4 or -1 to quit): ");
        scanf("%d", &movie_index);
        if (movie_index == -1) {
            active = false;
        } else if (movie_index >= 0 && movie_index <= 4) {
            int user_rating = get_user_rating();
            adjust_rating(&movie_database[movie_index], user_rating);
        } else {
            printf("Invalid input. Please enter a number between 0 and 4.\n");
        }
    }
    return 0;
}