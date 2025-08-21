//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE_LENGTH 100
#define MAX_DIRECTOR_LENGTH 50
#define MAX_ACTOR_LENGTH 50
#define MAX_RATING_LENGTH 20

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char director[MAX_DIRECTOR_LENGTH];
    char actor[MAX_ACTOR_LENGTH];
    char rating[MAX_RATING_LENGTH];
} Movie;

typedef struct {
    Movie movies[100];
    int num_movies;
} MovieDatabase;

void init_database(MovieDatabase* db) {
    db->num_movies = 0;
}

void add_movie(MovieDatabase* db, char* title, char* director, char* actor, char* rating) {
    if (db->num_movies >= 100) {
        printf("Database is full!\n");
        return;
    }

    Movie movie;
    strcpy(movie.title, title);
    strcpy(movie.director, director);
    strcpy(movie.actor, actor);
    strcpy(movie.rating, rating);

    db->movies[db->num_movies++] = movie;
}

void search_movie(MovieDatabase* db, char* title) {
    int index = -1;

    for (int i = 0; i < db->num_movies; i++) {
        if (strcmp(db->movies[i].title, title) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Movie not found!\n");
        return;
    }

    printf("Title: %s\n", db->movies[index].title);
    printf("Director: %s\n", db->movies[index].director);
    printf("Actor: %s\n", db->movies[index].actor);
    printf("Rating: %s\n", db->movies[index].rating);
}

int main() {
    MovieDatabase db;
    init_database(&db);

    add_movie(&db, "The Shawshank Redemption", "Frank Darabont", "Tim Robbins, Morgan Freeman", "9.3/10");
    add_movie(&db, "The Godfather", "Francis Ford Coppola", "Marlon Brando, Al Pacino", "9.2/10");
    add_movie(&db, "The Dark Knight", "Christopher Nolan", "Christian Bale, Heath Ledger", "9.0/10");

    search_movie(&db, "The Shawshank Redemption");
    search_movie(&db, "The Godfather");
    search_movie(&db, "The Dark Knight");

    return 0;
}