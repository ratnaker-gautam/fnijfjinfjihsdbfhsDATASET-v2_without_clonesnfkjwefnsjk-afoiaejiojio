//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RATINGS 100
#define MAX_MOVIES 50
#define MAX_NAME_LEN 50
#define RATING_SIZE sizeof(struct rating)

typedef struct {
    char title[MAX_NAME_LEN];
    int rating;
} rating;

typedef struct {
    char name[MAX_NAME_LEN];
    rating ratings[MAX_RATINGS];
    int num_ratings;
} movie;

void read_movie(movie *m, FILE *fp);
void print_movie(movie m);
void average_rating(movie m);

int main() {
    int i, j, num_movies;
    FILE *fp;
    movie movies[MAX_MOVIES];

    fp = fopen("ratings.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    fscanf(fp, "%d", &num_movies);

    for (i = 0; i < num_movies; i++) {
        read_movie(&movies[i], fp);
    }

    fclose(fp);

    for (i = 0; i < num_movies; i++) {
        print_movie(movies[i]);
        average_rating(movies[i]);
    }

    return 0;
}

void read_movie(movie *m, FILE *fp) {
    char title[MAX_NAME_LEN];

    fscanf(fp, "%s", title);
    strcpy(m->name, title);

    m->num_ratings = 0;

    while (m->num_ratings < MAX_RATINGS && fscanf(fp, "%d %s", &m->ratings[m->num_ratings].rating, title) != EOF) {
        strcpy(m->ratings[m->num_ratings].title, title);
        m->num_ratings++;
    }
}

void print_movie(movie m) {
    int i;

    printf("%s\n", m.name);
    printf("Ratings:\n");

    for (i = 0; i < m.num_ratings; i++) {
        printf("%s: %d\n", m.ratings[i].title, m.ratings[i].rating);
    }

    printf("\n");
}

void average_rating(movie m) {
    int i, sum = 0;

    for (i = 0; i < m.num_ratings; i++) {
        sum += m.ratings[i].rating;
    }

    printf("Average rating: %f\n", (float)sum / m.num_ratings);
}