//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_RATING 5.0
#define MIN_RATING 0.0
#define MAX_USERS 100
#define MAX_MOVIES 100
#define USER_NAME_LEN 20
#define MOVIE_NAME_LEN 20
#define COMMENT_LEN 100

typedef struct {
    char name[USER_NAME_LEN];
    double rating;
} User;

typedef struct {
    char name[MOVIE_NAME_LEN];
    double rating;
} Movie;

typedef struct {
    char name[USER_NAME_LEN];
    char comment[COMMENT_LEN];
} Review;

User users[MAX_USERS];
Movie movies[MAX_MOVIES];
Review reviews[MAX_USERS][MAX_MOVIES];

int num_users = 0;
int num_movies = 0;

void add_user(char* name) {
    strcpy(users[num_users].name, name);
    users[num_users].rating = 0.0;
    num_users++;
}

void add_movie(char* name) {
    strcpy(movies[num_movies].name, name);
    movies[num_movies].rating = 0.0;
    num_movies++;
}

void rate_movie(int user_id, int movie_id, double rating) {
    users[user_id].rating += rating;
    movies[movie_id].rating += rating;
}

void write_review(int user_id, int movie_id, char* comment) {
    strcpy(reviews[user_id][movie_id].name, users[user_id].name);
    strcpy(reviews[user_id][movie_id].comment, comment);
}

void print_user_stats(int user_id) {
    printf("User %s:\n", users[user_id].name);
    printf("Rating: %.2f\n", users[user_id].rating);
    printf("Reviews:\n");
    for (int i = 0; i < num_movies; i++) {
        if (reviews[user_id][i].comment[0]!= '\0') {
            printf("- %s: %s\n", movies[i].name, reviews[user_id][i].comment);
        }
    }
}

void print_movie_stats(int movie_id) {
    printf("Movie %s:\n", movies[movie_id].name);
    printf("Rating: %.2f\n", movies[movie_id].rating);
    printf("Reviews:\n");
    for (int i = 0; i < num_users; i++) {
        if (reviews[i][movie_id].comment[0]!= '\0') {
            printf("- %s: %s\n", users[i].name, reviews[i][movie_id].comment);
        }
    }
}

int main() {
    add_user("John");
    add_user("Jane");
    add_movie("The Shawshank Redemption");
    add_movie("The Godfather");
    rate_movie(0, 0, 5.0);
    write_review(0, 0, "Amazing movie!");
    print_user_stats(0);
    print_movie_stats(0);
    return 0;
}