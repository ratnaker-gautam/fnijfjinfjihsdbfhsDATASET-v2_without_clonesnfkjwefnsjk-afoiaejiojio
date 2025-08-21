//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RATINGS 5
#define MAX_RATING_VALUE 5

typedef struct {
    char title[100];
    char director[100];
    char actors[100];
    int ratings[MAX_RATINGS];
    int num_ratings;
} Movie;

void init_movie(Movie* movie) {
    strcpy(movie->title, "");
    strcpy(movie->director, "");
    strcpy(movie->actors, "");
    for (int i = 0; i < MAX_RATINGS; i++) {
        movie->ratings[i] = 0;
    }
    movie->num_ratings = 0;
}

void add_rating(Movie* movie, int rating) {
    if (movie->num_ratings >= MAX_RATINGS) {
        printf("Error: Movie already has maximum number of ratings.\n");
        return;
    }
    movie->ratings[movie->num_ratings] = rating;
    movie->num_ratings++;
}

int get_average_rating(Movie* movie) {
    int total_rating = 0;
    for (int i = 0; i < movie->num_ratings; i++) {
        total_rating += movie->ratings[i];
    }
    return total_rating / movie->num_ratings;
}

void print_movie(Movie* movie) {
    printf("Title: %s\n", movie->title);
    printf("Director: %s\n", movie->director);
    printf("Actors: %s\n", movie->actors);
    printf("Average rating: %d\n", get_average_rating(movie));
}

void main() {
    Movie movie;
    init_movie(&movie);

    char title[100];
    char director[100];
    char actors[100];

    printf("Enter movie title: ");
    scanf("%s", title);
    strcpy(movie.title, title);

    printf("Enter movie director: ");
    scanf("%s", director);
    strcpy(movie.director, director);

    printf("Enter movie actors: ");
    scanf("%s", actors);
    strcpy(movie.actors, actors);

    int choice;
    do {
        printf("1. Add rating\n");
        printf("2. Print movie\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            int rating;
            printf("Enter rating: ");
            scanf("%d", &rating);
            add_rating(&movie, rating);
            break;
        case 2:
            print_movie(&movie);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    } while (1);
}