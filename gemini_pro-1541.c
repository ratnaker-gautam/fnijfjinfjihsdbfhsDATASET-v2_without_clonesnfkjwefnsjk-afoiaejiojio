//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char title[50];
    char genre[20];
    int year;
    float rating;
} Movie;

typedef struct {
    Movie movies[100];
    int size;
} MovieList;

void addMovie(MovieList *list, Movie movie) {
    list->movies[list->size++] = movie;
}

void printMovie(Movie movie) {
    printf("Title: %s\n", movie.title);
    printf("Genre: %s\n", movie.genre);
    printf("Year: %d\n", movie.year);
    printf("Rating: %.1f\n\n", movie.rating);
}

void printMovieList(MovieList list) {
    for (int i = 0; i < list.size; i++) {
        printMovie(list.movies[i]);
    }
}

int main() {
    MovieList list;
    list.size = 0;

    Movie movie1 = {"The Shawshank Redemption", "Drama", 1994, 9.3};
    Movie movie2 = {"The Godfather", "Crime", 1972, 9.2};
    Movie movie3 = {"The Dark Knight", "Action", 2008, 9.0};
    Movie movie4 = {"12 Angry Men", "Drama", 1957, 9.0};
    Movie movie5 = {"Schindler's List", "Drama", 1993, 8.9};

    addMovie(&list, movie1);
    addMovie(&list, movie2);
    addMovie(&list, movie3);
    addMovie(&list, movie4);
    addMovie(&list, movie5);

    printMovieList(list);

    return 0;
}