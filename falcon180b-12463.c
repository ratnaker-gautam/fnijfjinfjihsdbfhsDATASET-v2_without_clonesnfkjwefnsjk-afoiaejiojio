//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE_LENGTH 100
#define MAX_DIRECTOR_LENGTH 50

// Define the movie rating system
#define RATING_G "G"
#define RATING_PG "PG"
#define RATING_PG13 "PG-13"
#define RATING_R "R"
#define RATING_NC17 "NC-17"

struct movie {
    char title[MAX_TITLE_LENGTH];
    char director[MAX_DIRECTOR_LENGTH];
    char rating[10];
    int runtime;
};

void add_movie(struct movie *movies, int count, char *title, char *director, char *rating, int runtime) {
    strcpy(movies[count].title, title);
    strcpy(movies[count].director, director);
    strcpy(movies[count].rating, rating);
    movies[count].runtime = runtime;
}

void display_movies(struct movie *movies, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s\n", movies[i].title);
        printf("Director: %s\n", movies[i].director);
        printf("Rating: %s\n", movies[i].rating);
        printf("Runtime: %d minutes\n\n", movies[i].runtime);
    }
}

int main() {
    struct movie movies[10];
    int count = 0;

    // Add some movies
    add_movie(movies, count, "The Shawshank Redemption", "Frank Darabont", RATING_R, 142);
    add_movie(movies, count, "The Godfather", "Francis Ford Coppola", RATING_R, 175);
    add_movie(movies, count, "The Dark Knight", "Christopher Nolan", RATING_PG13, 152);
    add_movie(movies, count, "The Silence of the Lambs", "Jonathan Demme", RATING_R, 118);
    add_movie(movies, count, "Pulp Fiction", "Quentin Tarantino", RATING_R, 154);

    // Display the movies
    display_movies(movies, count);

    return 0;
}