//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_USERS 10
#define MAX_MOVIES 100
#define MAX_RATINGS 1000
#define MAX_RATING_VALUE 5

typedef struct {
    char name[20];
    int ratings[MAX_MOVIES];
} user;

typedef struct {
    char title[50];
    int rating;
    int num_ratings;
} movie;

user users[MAX_USERS];
movie movies[MAX_MOVIES];

void init_users() {
    int i;
    for (i = 0; i < MAX_USERS; i++) {
        strcpy(users[i].name, "user");
        int j;
        for (j = 0; j < MAX_MOVIES; j++) {
            users[i].ratings[j] = 0;
        }
    }
}

void init_movies() {
    int i;
    for (i = 0; i < MAX_MOVIES; i++) {
        strcpy(movies[i].title, "movie");
        movies[i].rating = 0;
        movies[i].num_ratings = 0;
    }
}

void print_movies() {
    int i;
    for (i = 0; i < MAX_MOVIES; i++) {
        printf("%s\t%d\n", movies[i].title, movies[i].rating);
    }
}

void print_user(int user_id) {
    printf("User %d:\n", user_id);
    int i;
    for (i = 0; i < MAX_MOVIES; i++) {
        printf("%s\t%d\n", movies[i].title, users[user_id].ratings[i]);
    }
}

void rate_movie(int user_id, int movie_id, int rating) {
    movies[movie_id].rating += rating;
    movies[movie_id].num_ratings++;
    users[user_id].ratings[movie_id] = rating;
}

int main() {
    srand(time(0));
    init_users();
    init_movies();

    int num_users = rand() % MAX_USERS + 1;
    int num_movies = rand() % MAX_MOVIES + 1;

    int i;
    for (i = 0; i < num_users; i++) {
        printf("User %d joined the system.\n", i);
    }

    int j;
    for (j = 0; j < num_movies; j++) {
        strcpy(movies[j].title, "movie");
        movies[j].rating = rand() % MAX_RATING_VALUE + 1;
        movies[j].num_ratings = 0;
        printf("Movie %s was added to the system.\n", movies[j].title);
    }

    int k;
    for (k = 0; k < num_users; k++) {
        int l;
        for (l = 0; l < num_movies; l++) {
            rate_movie(k, l, rand() % MAX_RATING_VALUE + 1);
        }
    }

    print_movies();

    return 0;
}