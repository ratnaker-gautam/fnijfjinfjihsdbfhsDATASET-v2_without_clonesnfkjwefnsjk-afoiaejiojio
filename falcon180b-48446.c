//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOVIES 1000
#define MAX_RATINGS 10000

typedef struct {
    char title[100];
    int num_ratings;
    double avg_rating;
} Movie;

typedef struct {
    char username[20];
    int num_ratings;
} User;

Movie movies[MAX_MOVIES];
User users[100];

int num_movies = 0, num_users = 0;

void add_movie(char *title) {
    strcpy(movies[num_movies].title, title);
    num_movies++;
}

void add_user(char *username) {
    strcpy(users[num_users].username, username);
    num_users++;
}

void rate_movie(char *username, char *title, int rating) {
    int i, j;
    for (i = 0; i < num_movies; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            for (j = 0; j < num_users; j++) {
                if (strcmp(users[j].username, username) == 0) {
                    movies[i].num_ratings++;
                    movies[i].avg_rating += rating;
                    break;
                }
            }
            break;
        }
    }
}

void sort_movies() {
    int i, j;
    Movie temp;
    for (i = 0; i < num_movies - 1; i++) {
        for (j = i + 1; j < num_movies; j++) {
            if (movies[j].avg_rating > movies[i].avg_rating) {
                temp = movies[i];
                movies[i] = movies[j];
                movies[j] = temp;
            }
        }
    }
}

void print_movies() {
    sort_movies();
    printf("Top rated movies:\n");
    for (int i = 0; i < num_movies; i++) {
        printf("%s - %.2f\n", movies[i].title, movies[i].avg_rating);
    }
}

int main() {
    add_movie("The Shawshank Redemption");
    add_movie("The Godfather");
    add_movie("The Dark Knight");
    add_user("John");
    add_user("Jane");
    rate_movie("John", "The Shawshank Redemption", 5);
    rate_movie("John", "The Godfather", 4);
    rate_movie("Jane", "The Dark Knight", 3);
    print_movies();
    return 0;
}