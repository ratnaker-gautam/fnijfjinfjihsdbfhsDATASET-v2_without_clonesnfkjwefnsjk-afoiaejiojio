//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MOVIES 100
#define MAX_RATING 10
#define MAX_GENRE 20

typedef struct {
    char title[50];
    int year;
    float rating;
    char genre[MAX_GENRE];
} Movie;

void generate_random_rating(Movie *movie) {
    int rating_components = 5;
    int i;
    float rating_sum = 0;

    srand(time(NULL));

    for (i = 0; i < rating_components; i++) {
        rating_sum += rand() % (MAX_RATING + 1);
    }

    movie->rating = rating_sum / rating_components;
}

void generate_random_genre(char *genre) {
    int genre_components = 3;
    int i;
    char genres[][10] = {"Sci-Fi", "Fantasy", "Horror", "Comedy", "Drama", "Romance", "Thriller", "Mystery", "Action", "Adventure"};

    for (i = 0; i < genre_components; i++) {
        strcat(genre, genres[rand() % 10]);
        if (i < genre_components - 1) {
            strcat(genre, ", ");
        }
    }
}

int main() {
    Movie movies[MAX_MOVIES];
    int movie_index = 0;

    printf("\n------ Welcome to Cinemagica's Whimsical Wonderland Movie Rating System ------\n");

    while (movie_index < MAX_MOVIES) {
        generate_random_genre(movies[movie_index].genre);
        generate_random_rating(&movies[movie_index]);

        printf("\nTitle: %s\nYear: %d\nGenre: %s\nRating: %.1f\n", movies[movie_index].title, movies[movie_index].year, movies[movie_index].genre, movies[movie_index].rating);

        movie_index++;
    }

    printf("\n------ Movie Generation Complete! ------\n");

    return 0;
}