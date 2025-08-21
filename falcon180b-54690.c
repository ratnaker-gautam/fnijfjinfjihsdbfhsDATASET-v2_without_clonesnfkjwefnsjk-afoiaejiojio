//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 1000

typedef struct {
    char title[100];
    int rating;
} Movie;

typedef struct {
    int num_movies;
    Movie movies[MAX_MOVIES];
} MovieDatabase;

void init_database(MovieDatabase* db) {
    db->num_movies = 0;
}

void add_movie(MovieDatabase* db, char* title, int rating) {
    if (db->num_movies >= MAX_MOVIES) {
        printf("Error: database is full.\n");
        return;
    }

    strcpy(db->movies[db->num_movies].title, title);
    db->movies[db->num_movies].rating = rating;
    db->num_movies++;
}

void print_movies(MovieDatabase* db) {
    printf("Movie Database:\n");
    for (int i = 0; i < db->num_movies; i++) {
        printf("%s - %d stars\n", db->movies[i].title, db->movies[i].rating);
    }
}

void rate_movie(MovieDatabase* db, char* title, int rating) {
    for (int i = 0; i < db->num_movies; i++) {
        if (strcmp(db->movies[i].title, title) == 0) {
            db->movies[i].rating = rating;
            return;
        }
    }

    printf("Error: movie not found.\n");
}

int main() {
    srand(time(NULL));

    MovieDatabase db;
    init_database(&db);

    add_movie(&db, "The Shawshank Redemption", rand() % 101);
    add_movie(&db, "The Godfather", rand() % 101);
    add_movie(&db, "The Dark Knight", rand() % 101);

    print_movies(&db);

    rate_movie(&db, "The Shawshank Redemption", 101);

    print_movies(&db);

    return 0;
}