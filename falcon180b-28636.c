//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATERS 1000
#define MAX_RATINGS 10000

typedef struct {
    char title[50];
    int year;
    float rating;
    int num_raters;
} movie;

typedef struct {
    int user_id;
    int movie_id;
    float rating;
} rating;

movie movies[MAX_MOVIES];
rating ratings[MAX_RATINGS];

int num_movies = 0, num_raters = 0, num_ratings = 0;

void add_movie(char* title, int year) {
    strcpy(movies[num_movies].title, title);
    movies[num_movies].year = year;
    movies[num_movies].rating = 0.0;
    movies[num_movies].num_raters = 0;
    num_movies++;
}

void add_rating(int user_id, int movie_id, float rating) {
    ratings[num_ratings].user_id = user_id;
    ratings[num_ratings].movie_id = movie_id;
    ratings[num_ratings].rating = rating;
    num_ratings++;
}

void calculate_ratings() {
    for (int i = 0; i < num_movies; i++) {
        movies[i].rating = (float)movies[i].num_raters / (float)num_raters;
    }
}

void print_movies() {
    for (int i = 0; i < num_movies; i++) {
        printf("%s (%d) - %.2f\n", movies[i].title, movies[i].year, movies[i].rating);
    }
}

int main() {
    add_movie("The Shawshank Redemption", 1994);
    add_movie("The Godfather", 1972);
    add_movie("The Dark Knight", 2008);

    add_rating(1, 0, 5.0);
    add_rating(2, 0, 4.5);
    add_rating(3, 0, 5.0);
    add_rating(4, 0, 4.0);
    add_rating(5, 0, 4.5);
    add_rating(6, 0, 5.0);
    add_rating(7, 0, 4.0);
    add_rating(8, 0, 4.5);
    add_rating(9, 0, 5.0);

    calculate_ratings();
    print_movies();

    return 0;
}