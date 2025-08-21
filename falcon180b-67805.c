//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_RATINGS 10
#define MAX_RATING_LENGTH 50
#define MAX_MOVIES 100

struct movie {
    char title[MAX_RATING_LENGTH];
    int rating;
    int num_ratings;
};

struct rating {
    char username[MAX_RATING_LENGTH];
    int rating;
    time_t timestamp;
};

struct movie movies[MAX_MOVIES];
struct rating ratings[MAX_RATINGS];
int num_movies = 0;
int num_ratings = 0;

void add_movie(char* title) {
    strcpy(movies[num_movies].title, title);
    movies[num_movies].rating = 0;
    movies[num_movies].num_ratings = 0;
    num_movies++;
}

void add_rating(char* username, int rating) {
    strcpy(ratings[num_ratings].username, username);
    ratings[num_ratings].rating = rating;
    ratings[num_ratings].timestamp = time(NULL);
    num_ratings++;
}

void print_movies() {
    printf("Movies:\n");
    for (int i = 0; i < num_movies; i++) {
        printf("%s - %d ratings\n", movies[i].title, movies[i].num_ratings);
    }
}

void print_ratings() {
    printf("Ratings:\n");
    for (int i = 0; i < num_ratings; i++) {
        printf("%s - %d stars - %s\n", ratings[i].username, ratings[i].rating, ctime(&ratings[i].timestamp));
    }
}

int main() {
    add_movie("The Shawshank Redemption");
    add_movie("The Godfather");
    add_movie("The Dark Knight");

    add_rating("John Doe", 5);
    add_rating("Jane Doe", 4);
    add_rating("Bob Smith", 3);

    print_movies();
    print_ratings();

    return 0;
}