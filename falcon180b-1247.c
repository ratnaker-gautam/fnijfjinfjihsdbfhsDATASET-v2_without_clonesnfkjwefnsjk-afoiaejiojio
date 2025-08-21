//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RATINGS 100
#define MAX_USERS 1000

typedef struct {
    char movie_title[50];
    int num_ratings;
    int total_rating;
} Movie;

typedef struct {
    char username[20];
    int num_ratings;
    int user_id;
} User;

Movie movies[MAX_RATINGS];
User users[MAX_USERS];

int movie_count = 0;
int user_count = 0;

void add_movie(char *movie_title) {
    strcpy(movies[movie_count].movie_title, movie_title);
    movies[movie_count].num_ratings = 0;
    movies[movie_count].total_rating = 0;
    movie_count++;
}

void add_user(char *username) {
    strcpy(users[user_count].username, username);
    users[user_count].num_ratings = 0;
    users[user_count].user_id = user_count;
    user_count++;
}

void rate_movie(int user_id, int movie_id, int rating) {
    movies[movie_id].num_ratings++;
    movies[movie_id].total_rating += rating;
    users[user_id].num_ratings++;
}

void display_ratings(int movie_id) {
    printf("Movie Title: %s\n", movies[movie_id].movie_title);
    printf("Number of Ratings: %d\n", movies[movie_id].num_ratings);
    printf("Average Rating: %.2f\n\n", (float)movies[movie_id].total_rating / movies[movie_id].num_ratings);
}

void display_user_ratings(int user_id) {
    printf("User: %s\n", users[user_id].username);
    printf("Number of Ratings: %d\n", users[user_id].num_ratings);
}

int main() {
    add_movie("The Shawshank Redemption");
    add_movie("The Godfather");
    add_movie("The Dark Knight");

    add_user("John");
    add_user("Jane");

    rate_movie(0, 0, 5);
    rate_movie(0, 1, 4);
    rate_movie(1, 0, 4);
    rate_movie(1, 1, 5);
    rate_movie(1, 2, 3);

    display_ratings(0);
    display_ratings(1);
    display_ratings(2);

    display_user_ratings(0);
    display_user_ratings(1);

    return 0;
}