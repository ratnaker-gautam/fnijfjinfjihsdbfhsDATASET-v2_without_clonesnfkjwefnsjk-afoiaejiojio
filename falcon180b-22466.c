//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 100

typedef struct {
    char title[50];
    int year;
    int rating;
    int num_votes;
} movie;

movie movies[MAX_MOVIES];
int num_movies;

void add_movie(char *title, int year) {
    movie temp;
    strcpy(temp.title, title);
    temp.year = year;
    temp.rating = 0;
    temp.num_votes = 0;
    for (int i = 0; i < num_movies; i++) {
        if (strcmp(movies[i].title, temp.title) == 0) {
            printf("Movie already exists.\n");
            return;
        }
    }
    movies[num_movies] = temp;
    num_movies++;
}

void rate_movie(char *title, int rating) {
    for (int i = 0; i < num_movies; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            movies[i].rating += rating;
            movies[i].num_votes++;
            printf("%s's rating is now %.1f.\n", title, (float)movies[i].rating / movies[i].num_votes);
            return;
        }
    }
    printf("Movie not found.\n");
}

void print_movies() {
    for (int i = 0; i < num_movies; i++) {
        printf("%s (%d): %.1f\n", movies[i].title, movies[i].year, (float)movies[i].rating / movies[i].num_votes);
    }
}

int main() {
    num_movies = 0;
    add_movie("The Godfather", 1972);
    add_movie("The Shawshank Redemption", 1994);
    add_movie("The Dark Knight", 2008);
    rate_movie("The Godfather", 10);
    rate_movie("The Shawshank Redemption", 9);
    rate_movie("The Dark Knight", 8);
    rate_movie("The Godfather", 10);
    print_movies();
    return 0;
}