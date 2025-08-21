//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 5
#define MAX_GENRES 10

typedef struct {
    char title[50];
    int ratings[MAX_RATINGS];
    char genres[MAX_GENRES][20];
    int num_genres;
} Movie;

void read_movies(Movie movies[], int num_movies) {
    FILE *fp = fopen("movies.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open movies file.\n");
        exit(1);
    }

    int i = 0;
    while (fscanf(fp, "%s %d %d", movies[i].title, &movies[i].num_genres, movies[i].ratings[0])!= EOF) {
        for (int j = 0; j < movies[i].num_genres; j++) {
            fscanf(fp, "%s", movies[i].genres[j]);
        }
        i++;
    }

    fclose(fp);
}

void display_movies(Movie movies[], int num_movies) {
    for (int i = 0; i < num_movies; i++) {
        printf("%s\n", movies[i].title);
        for (int j = 0; j < movies[i].num_genres; j++) {
            printf("\t%s\n", movies[i].genres[j]);
        }
        for (int j = 0; j < MAX_RATINGS; j++) {
            if (movies[i].ratings[j] > 0) {
                printf("\tRating %d: %d stars\n", j + 1, movies[i].ratings[j]);
            }
        }
        printf("\n");
    }
}

void add_rating(Movie movies[], int num_movies, char *title) {
    int found = 0;
    for (int i = 0; i < num_movies; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Error: Movie not found.\n");
        return;
    }

    int rating;
    printf("Enter your rating for %s (1-5 stars): ", title);
    scanf("%d", &rating);

    for (int i = 0; i < MAX_RATINGS; i++) {
        if (movies[i].ratings[i] == 0) {
            movies[i].ratings[i] = rating;
            break;
        }
    }

    printf("Rating added.\n");
}

int main() {
    Movie movies[MAX_MOVIES];
    int num_movies = 0;

    read_movies(movies, num_movies);

    while (1) {
        printf("\nMovie Rating System\n");
        printf("1. Display movies\n");
        printf("2. Add rating\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            display_movies(movies, num_movies);
            break;
        case 2:
            char title[50];
            printf("Enter the title of the movie: ");
            scanf("%s", title);
            add_rating(movies, num_movies, title);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}