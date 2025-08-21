//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_MOVIE_NAME_LENGTH 64
#define MAX_RATING 10
#define MAX_RATING_LENGTH 3

typedef struct {
    char movie_name[MAX_MOVIE_NAME_LENGTH];
    char rating[MAX_RATING_LENGTH];
} MovieRating;

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    MovieRating movie_rating;
    int num_movies = 0;
    int i;

    file = fopen("movie_ratings.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (num_movies >= MAX_MOVIE_NAME_LENGTH) {
            printf("Error: Too many movies.\n");
            return 1;
        }
        strcpy(movie_rating.movie_name, line);
        movie_rating.rating[0] = '\0';
        num_movies++;
    }

    fclose(file);

    file = fopen("movie_ratings.txt", "w");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    for (i = 0; i < num_movies; i++) {
        fprintf(file, "%s %s\n", movie_rating.movie_name, movie_rating.rating);
    }

    fclose(file);

    return 0;
}