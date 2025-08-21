//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_USER_COUNT 10
#define MAX_MOVIE_COUNT 100
#define MAX_RATING_COUNT 1000
#define MAX_USER_NAME_LENGTH 50
#define MAX_MOVIE_TITLE_LENGTH 100
#define MAX_RATING_TEXT_LENGTH 100

typedef struct {
    char name[MAX_USER_NAME_LENGTH + 1];
    int rating_count;
    int ratings[MAX_RATING_COUNT];
} user_t;

typedef struct {
    char title[MAX_MOVIE_TITLE_LENGTH + 1];
    int rating_count;
    int total_rating;
} movie_t;

int user_count = 0;
int movie_count = 0;
user_t users[MAX_USER_COUNT];
movie_t movies[MAX_MOVIE_COUNT];

void add_user(char* name) {
    strcpy(users[user_count].name, name);
    users[user_count].rating_count = 0;
    user_count++;
}

void add_movie(char* title) {
    strcpy(movies[movie_count].title, title);
    movies[movie_count].rating_count = 0;
    movies[movie_count].total_rating = 0;
    movie_count++;
}

void rate_movie(int user_id, int movie_id, int rating) {
    if (user_id >= 0 && user_id < user_count && movie_id >= 0 && movie_id < movie_count) {
        users[user_id].ratings[users[user_id].rating_count++] = rating;
        movies[movie_id].rating_count++;
        movies[movie_id].total_rating += rating;
    }
}

void print_user_ratings(int user_id) {
    if (user_id >= 0 && user_id < user_count) {
        printf("User %s ratings:\n", users[user_id].name);
        for (int i = 0; i < users[user_id].rating_count; i++) {
            printf("%d\n", users[user_id].ratings[i]);
        }
    }
}

void print_movie_ratings(int movie_id) {
    if (movie_id >= 0 && movie_id < movie_count) {
        printf("Movie %s ratings:\n", movies[movie_id].title);
        int total_rating = movies[movie_id].total_rating;
        int rating_count = movies[movie_id].rating_count;
        if (rating_count > 0) {
            float average_rating = (float)total_rating / rating_count;
            printf("Average rating: %.1f\n", average_rating);
        }
    }
}

int main() {
    add_user("Alice");
    add_user("Bob");
    add_user("Charlie");
    add_movie("The Shawshank Redemption");
    add_movie("The Godfather");
    rate_movie(0, 0, 5);
    rate_movie(1, 0, 4);
    rate_movie(2, 0, 3);
    rate_movie(0, 1, 4);
    rate_movie(1, 1, 5);
    rate_movie(2, 1, 2);
    print_user_ratings(0);
    print_user_ratings(1);
    print_user_ratings(2);
    print_movie_ratings(0);
    print_movie_ratings(1);
    return 0;
}