//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_TITLE_LEN 100
#define MAX_RATING_LEN 10

struct movie {
    char title[MAX_TITLE_LEN];
    char director[MAX_NAME_LEN];
    char cast[MAX_NAME_LEN];
    char rating[MAX_RATING_LEN];
};

struct movie* create_movie(char* title, char* director, char* cast, char* rating) {
    struct movie* movie = (struct movie*)malloc(sizeof(struct movie));
    strcpy(movie->title, title);
    strcpy(movie->director, director);
    strcpy(movie->cast, cast);
    strcpy(movie->rating, rating);
    return movie;
}

struct movie* read_movie(FILE* file) {
    char line[100];
    char* token;
    struct movie* movie = malloc(sizeof(struct movie));

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, " \t\n");
        if (token == NULL) {
            break;
        }

        if (strcmp(token, "Title:") == 0) {
            token = strtok(NULL, " \t\n");
            strcpy(movie->title, token);
        } else if (strcmp(token, "Director:") == 0) {
            token = strtok(NULL, " \t\n");
            strcpy(movie->director, token);
        } else if (strcmp(token, "Cast:") == 0) {
            token = strtok(NULL, " \t\n");
            strcpy(movie->cast, token);
        } else if (strcmp(token, "Rating:") == 0) {
            token = strtok(NULL, " \t\n");
            strcpy(movie->rating, token);
        }
    }

    return movie;
}

int main() {
    FILE* file = fopen("movies.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    struct movie* movie = read_movie(file);

    printf("Title: %s\n", movie->title);
    printf("Director: %s\n", movie->director);
    printf("Cast: %s\n", movie->cast);
    printf("Rating: %s\n", movie->rating);

    free(movie);
    fclose(file);

    return 0;
}