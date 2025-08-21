//Code Llama-13B DATASET v1.0 Category: Movie Rating System ; Style: mathematical
#include <stdio.h>

// Define a structure to represent a movie
struct movie {
    char title[50];
    int year;
    float rating;
};

// Function to print the movie information
void print_movie(struct movie m) {
    printf("%s (%d) - %.1f/10\n", m.title, m.year, m.rating);
}

// Function to calculate the average rating of a list of movies
float average_rating(struct movie* movies, int n) {
    float sum = 0;
    for (int i = 0; i < n; i++) {
        sum += movies[i].rating;
    }
    return sum / n;
}

// Function to calculate the standard deviation of a list of movies
float std_dev(struct movie* movies, int n) {
    float avg = average_rating(movies, n);
    float sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (movies[i].rating - avg) * (movies[i].rating - avg);
    }
    return sqrt(sum / n);
}

int main() {
    // Initialize a list of movies
    struct movie movies[3] = {
        {"The Shawshank Redemption", 1994, 9.3},
        {"The Godfather", 1972, 9.2},
        {"The Dark Knight", 2008, 9.0}
    };

    // Print the average rating of the movies
    float avg = average_rating(movies, 3);
    printf("Average rating: %.1f/10\n", avg);

    // Print the standard deviation of the movies
    float std = std_dev(movies, 3);
    printf("Standard deviation: %.1f/10\n", std);

    // Print the information of each movie
    for (int i = 0; i < 3; i++) {
        print_movie(movies[i]);
    }

    return 0;
}