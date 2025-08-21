//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 10

typedef struct {
    char title[50];
    int ratings[MAX_RATINGS];
    int num_ratings;
    float average_rating;
} Movie;

void print_movie(Movie movie) {
    printf("Title: %s\n", movie.title);
    printf("Ratings:");
    for (int i = 0; i < movie.num_ratings; i++) {
        printf(" %d", movie.ratings[i]);
    }
    printf("\nAverage rating: %.2f\n", movie.average_rating);
}

void add_rating(Movie* movie, int rating) {
    if (movie->num_ratings >= MAX_RATINGS) {
        printf("Error: Maximum number of ratings reached.\n");
        return;
    }
    movie->ratings[movie->num_ratings] = rating;
    movie->num_ratings++;
    movie->average_rating = (float) movie->num_ratings / movie->ratings[0];
}

int main() {
    srand(time(NULL));

    Movie movies[MAX_MOVIES];
    int num_movies = 0;

    while (num_movies < MAX_MOVIES) {
        char title[50];
        sprintf(title, "The %s of Sherlock Holmes", rand() % 2? "Adventure" : "Mystery");
        Movie movie = {.title = title,.num_ratings = 0};
        for (int i = 0; i < MAX_RATINGS; i++) {
            int rating = rand() % 5 + 1;
            add_rating(&movie, rating);
        }
        movies[num_movies++] = movie;
    }

    printf("Movie Ratings:\n");
    for (int i = 0; i < num_movies; i++) {
        print_movie(movies[i]);
    }

    return 0;
}