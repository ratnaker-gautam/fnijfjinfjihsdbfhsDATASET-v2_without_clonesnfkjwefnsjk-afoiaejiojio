//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_MOVIES 10
#define MAX_RATINGS 5

typedef struct {
    char name[20];
    int rating[MAX_MOVIES];
} Player;

typedef struct {
    char title[50];
    int rating[MAX_PLAYERS];
} Movie;

void init_movies(Movie *movies) {
    int i;
    for (i = 0; i < MAX_MOVIES; i++) {
        strcpy(movies[i].title, "Movie ");
        sprintf(&movies[i].title[6], "%d", i + 1);
    }
}

void init_players(Player *players) {
    int i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "Player ");
        sprintf(&players[i].name[7], "%d", i + 1);
    }
}

int main() {
    Player players[MAX_PLAYERS];
    Movie movies[MAX_MOVIES];
    int num_players, num_movies;

    srand(time(NULL));
    num_players = rand() % MAX_PLAYERS + 1;
    num_movies = rand() % MAX_MOVIES + 1;

    init_players(players);
    init_movies(movies);

    int i, j;
    for (i = 0; i < num_players; i++) {
        for (j = 0; j < num_movies; j++) {
            players[i].rating[j] = rand() % 6;
        }
    }

    int total_ratings = 0;
    for (i = 0; i < num_players; i++) {
        total_ratings += players[i].rating[0];
    }

    printf("Welcome to the C Movie Rating System!\n");
    printf("There are %d players and %d movies.\n", num_players, num_movies);

    int max_rating = 0;
    for (i = 0; i < num_movies; i++) {
        int movie_rating = 0;
        for (j = 0; j < num_players; j++) {
            movie_rating += players[j].rating[i];
        }
        if (movie_rating > max_rating) {
            max_rating = movie_rating;
        }
    }

    printf("The highest rated movie is 'Movie %d' with a rating of %d out of 30.\n", max_rating / 6 + 1, max_rating);

    return 0;
}