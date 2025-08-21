//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE_LEN 100
#define MAX_DIRECTOR_LEN 100
#define MAX_ACTOR_LEN 100
#define MAX_GENRE_LEN 100
#define MAX_COMMENT_LEN 200

typedef struct {
    char title[MAX_TITLE_LEN];
    char director[MAX_DIRECTOR_LEN];
    char actors[MAX_ACTOR_LEN];
    char genre[MAX_GENRE_LEN];
    char comment[MAX_COMMENT_LEN];
    int rating;
} Movie;

void print_movie(Movie *movie) {
    printf("Title: %s\n", movie->title);
    printf("Director: %s\n", movie->director);
    printf("Actors: %s\n", movie->actors);
    printf("Genre: %s\n", movie->genre);
    printf("Comment: %s\n", movie->comment);
    printf("Rating: %d\n", movie->rating);
}

int main() {
    Movie movie;
    char title[MAX_TITLE_LEN] = {0};
    char director[MAX_DIRECTOR_LEN] = {0};
    char actors[MAX_ACTOR_LEN] = {0};
    char genre[MAX_GENRE_LEN] = {0};
    char comment[MAX_COMMENT_LEN] = {0};
    int rating = 0;
    char input[1000] = {0};

    printf("Welcome to the Movie Rating System!\n");
    printf("Please enter the movie title: ");
    fgets(title, MAX_TITLE_LEN, stdin);
    strcpy(movie.title, title);

    printf("Please enter the movie director: ");
    fgets(director, MAX_DIRECTOR_LEN, stdin);
    strcpy(movie.director, director);

    printf("Please enter the movie actors: ");
    fgets(actors, MAX_ACTOR_LEN, stdin);
    strcpy(movie.actors, actors);

    printf("Please enter the movie genre: ");
    fgets(genre, MAX_GENRE_LEN, stdin);
    strcpy(movie.genre, genre);

    printf("Please enter the movie comment: ");
    fgets(comment, MAX_COMMENT_LEN, stdin);
    strcpy(movie.comment, comment);

    printf("Please enter the movie rating (0-10): ");
    fgets(input, 1000, stdin);
    rating = atoi(input);
    movie.rating = rating;

    printf("\nHere's your movie:\n");
    print_movie(&movie);

    return 0;
}