//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_USERS 50
#define MAX_RATINGS 1000

typedef struct {
    char title[50];
    int year;
    int rating;
} Movie;

typedef struct {
    char name[30];
    int age;
} User;

typedef struct {
    int user_id;
    int movie_id;
    int rating;
} Rating;

Movie movies[MAX_MOVIES];
User users[MAX_USERS];
Rating ratings[MAX_RATINGS];
int num_movies, num_users, num_ratings;

void add_movie(char* title, int year, int rating) {
    if (num_movies >= MAX_MOVIES) {
        printf("Error: Maximum number of movies reached.\n");
        return;
    }
    strcpy(movies[num_movies].title, title);
    movies[num_movies].year = year;
    movies[num_movies].rating = rating;
    num_movies++;
}

void add_user(char* name, int age) {
    if (num_users >= MAX_USERS) {
        printf("Error: Maximum number of users reached.\n");
        return;
    }
    strcpy(users[num_users].name, name);
    users[num_users].age = age;
    num_users++;
}

void rate_movie(int user_id, int movie_id, int rating) {
    if (num_ratings >= MAX_RATINGS) {
        printf("Error: Maximum number of ratings reached.\n");
        return;
    }
    ratings[num_ratings].user_id = user_id;
    ratings[num_ratings].movie_id = movie_id;
    ratings[num_ratings].rating = rating;
    num_ratings++;
}

void print_movies() {
    printf("Movies:\n");
    for (int i = 0; i < num_movies; i++) {
        printf("%d. %s (%d) - %d\n", i+1, movies[i].title, movies[i].year, movies[i].rating);
    }
}

void print_users() {
    printf("Users:\n");
    for (int i = 0; i < num_users; i++) {
        printf("%d. %s (%d years old)\n", i+1, users[i].name, users[i].age);
    }
}

void print_ratings() {
    printf("Ratings:\n");
    for (int i = 0; i < num_ratings; i++) {
        printf("%d. User %d rated movie %d with %d stars.\n", i+1, ratings[i].user_id, ratings[i].movie_id, ratings[i].rating);
    }
}

int main() {
    num_movies = 0;
    num_users = 0;
    num_ratings = 0;

    add_movie("The Shawshank Redemption", 1994, 9);
    add_movie("The Godfather", 1972, 9);
    add_movie("The Dark Knight", 2008, 8);

    add_user("John Doe", 30);
    add_user("Jane Smith", 25);

    rate_movie(1, 0, 5);
    rate_movie(1, 1, 8);
    rate_movie(1, 2, 7);

    rate_movie(2, 0, 9);
    rate_movie(2, 1, 7);
    rate_movie(2, 2, 6);

    print_movies();
    print_users();
    print_ratings();

    return 0;
}