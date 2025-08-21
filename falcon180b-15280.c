//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define MAX_RATINGS 5

struct rating {
    char critic[MAX_LENGTH];
    int score;
};

struct movie {
    char title[MAX_LENGTH];
    int num_ratings;
    struct rating ratings[MAX_RATINGS];
};

void add_rating(struct movie* movie, char* critic, int score) {
    if (movie->num_ratings >= MAX_RATINGS) {
        printf("Error: Maximum number of ratings reached.\n");
        return;
    }

    strcpy(movie->ratings[movie->num_ratings].critic, critic);
    movie->ratings[movie->num_ratings].score = score;
    movie->num_ratings++;
}

void display_ratings(struct movie* movie) {
    printf("Ratings for %s:\n", movie->title);
    for (int i = 0; i < movie->num_ratings; i++) {
        printf("%s: %d\n", movie->ratings[i].critic, movie->ratings[i].score);
    }
}

int main() {
    struct movie movie;

    strcpy(movie.title, "The Shawshank Redemption");

    add_rating(&movie, "Roger Ebert", 10);
    add_rating(&movie, "Gene Siskel", 9);
    add_rating(&movie, "Peter Travers", 8);

    display_ratings(&movie);

    return 0;
}