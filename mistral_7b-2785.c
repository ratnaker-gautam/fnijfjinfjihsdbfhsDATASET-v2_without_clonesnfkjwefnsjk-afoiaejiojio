//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_REVIEW 200
#define MIN_RATING 0
#define MAX_RATING 10

typedef struct movie {
    char title[50];
    int rating;
    struct movie *next;
    struct review *reviews;
} movie;

typedef struct review {
    char comment[MAX_REVIEW];
    struct review *next;
} review;

void addMovie(movie **head, char *title, int rating) {
    movie *newMovie = (movie *) malloc(sizeof(movie));
    if (!newMovie) {
        printf("Memory error\n");
        return;
    }

    strcpy(newMovie->title, title);
    newMovie->rating = rating;
    newMovie->next = *head;
    newMovie->reviews = NULL;

    *head = newMovie;
}

void addReview(movie *movie, char *comment) {
    review *newReview = (review *) malloc(sizeof(review));
    if (!newReview) {
        printf("Memory error\n");
        return;
    }

    strcpy(newReview->comment, comment);
    newReview->next = movie->reviews;
    movie->reviews = newReview;
}

void printMovie(movie *movie) {
    printf("%s (%d)\n", movie->title, movie->rating);
    if (movie->reviews != NULL) {
        printf("Reviews:\n");
        movie = movie->next;
        printReviewRecursive(movie->reviews);
    }
}

void printReviewRecursive(review *review) {
    if (review != NULL) {
        printf("%s\n", review->comment);
        printReviewRecursive(review->next);
    }
}

void printMoviesRecursive(movie *head) {
    if (head != NULL) {
        printMovie(head);
        printMoviesRecursive(head->next);
    }
}

int main() {
    movie *movies = NULL;

    addMovie(&movies, "Movie1", 8);
    addMovie(&movies, "Movie2", 5);
    addMovie(&movies, "Movie3", 9);

    addReview(movies, "Great movie!");
    addReview(movies, "Average movie.");
    addReview(movies, "Best movie ever!");

    printMoviesRecursive(movies);

    return 0;
}