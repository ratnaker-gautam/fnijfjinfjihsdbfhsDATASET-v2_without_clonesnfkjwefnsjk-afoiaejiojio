//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOVIE_LENGTH 100
#define MAX_RATING_LENGTH 20

struct movie {
    char title[MAX_MOVIE_LENGTH];
    char rating[MAX_RATING_LENGTH];
};

struct movie movies[100];
int num_movies = 0;

void add_movie(char* title, char* rating) {
    strcpy(movies[num_movies].title, title);
    strcpy(movies[num_movies].rating, rating);
    num_movies++;
}

void display_movies() {
    printf("Movie List:\n");
    for (int i = 0; i < num_movies; i++) {
        printf("%d. %s - %s\n", i+1, movies[i].title, movies[i].rating);
    }
}

void sort_movies(int (*comparator)(const void*, const void*)) {
    for (int i = 0; i < num_movies-1; i++) {
        for (int j = i+1; j < num_movies; j++) {
            if (comparator(&movies[i], &movies[j]) > 0) {
                struct movie temp = movies[i];
                movies[i] = movies[j];
                movies[j] = temp;
            }
        }
    }
}

int compare_movies_by_rating() {
    char* rating1 = movies[0].rating;
    char* rating2 = movies[1].rating;
    int result = strcmp(rating1, rating2);
    return result;
}

int compare_movies_by_title() {
    char* title1 = movies[0].title;
    char* title2 = movies[1].title;
    int result = strcmp(title1, title2);
    return result;
}

int main() {
    add_movie("The Shawshank Redemption", "10/10");
    add_movie("The Godfather", "9/10");
    add_movie("Pulp Fiction", "8/10");
    add_movie("The Dark Knight", "9/10");
    add_movie("Forrest Gump", "8/10");

    display_movies();

    sort_movies(compare_movies_by_rating);
    display_movies();

    sort_movies(compare_movies_by_title);
    display_movies();

    return 0;
}