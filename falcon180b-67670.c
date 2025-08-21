//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_FILMS 100
#define MAX_RATINGS 10
#define MAX_RATING_LEVELS 5
#define MAX_RATING_NAME_LENGTH 20
#define MAX_RATING_LEVEL_NAME_LENGTH 10

typedef struct {
    char title[MAX_FILMS];
    int ratings[MAX_RATINGS];
    int num_ratings;
    char rating_level_names[MAX_RATING_LEVELS][MAX_RATING_LEVEL_NAME_LENGTH];
    int rating_levels[MAX_RATING_LEVELS];
} Film;

void init_film(Film* film) {
    film->num_ratings = 0;
}

void add_rating(Film* film, int rating) {
    if (film->num_ratings >= MAX_RATINGS) {
        printf("Error: film already has maximum number of ratings\n");
        return;
    }
    film->ratings[film->num_ratings] = rating;
    film->num_ratings++;
}

void set_rating_level(Film* film, int level, int rating) {
    if (level >= MAX_RATING_LEVELS) {
        printf("Error: rating level out of range\n");
        return;
    }
    film->rating_levels[level] = rating;
}

void set_rating_level_name(Film* film, int level, char* name) {
    if (level >= MAX_RATING_LEVELS) {
        printf("Error: rating level out of range\n");
        return;
    }
    strcpy(film->rating_level_names[level], name);
}

void print_ratings(Film* film) {
    printf("Ratings for %s:\n", film->title);
    for (int i = 0; i < film->num_ratings; i++) {
        printf("%d\n", film->ratings[i]);
    }
}

void print_rating_levels(Film* film) {
    printf("Rating levels for %s:\n", film->title);
    for (int i = 0; i < film->num_ratings; i++) {
        printf("%s: %d\n", film->rating_level_names[i], film->rating_levels[i]);
    }
}

void main() {
    Film film;
    init_film(&film);
    add_rating(&film, 4);
    add_rating(&film, 5);
    set_rating_level(&film, 0, 4);
    set_rating_level(&film, 1, 5);
    set_rating_level_name(&film, 0, "Poor");
    set_rating_level_name(&film, 1, "Excellent");
    print_ratings(&film);
    print_rating_levels(&film);
}