//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RATING_SIZE 5
#define MOVIE_SIZE 100

typedef struct {
    char title[50];
    int rating[RATING_SIZE];
    int num_ratings;
} Movie;

void init_movie(Movie *movie) {
    for (int i = 0; i < RATING_SIZE; i++) {
        movie->rating[i] = 0;
    }
    movie->num_ratings = 0;
}

void add_rating(Movie *movie, int rating) {
    movie->rating[rating - 1]++;
    movie->num_ratings++;
}

void print_movie(Movie *movie) {
    printf("Title: %s\n", movie->title);
    for (int i = 1; i <= 5; i++) {
        printf("%d stars: %d\n", i, movie->rating[i - 1]);
    }
}

int main() {
    srand(time(NULL));

    Movie movies[MOVIE_SIZE];
    for (int i = 0; i < MOVIE_SIZE; i++) {
        movies[i].title[0] = '\0';
        init_movie(&movies[i]);
    }

    int choice;
    do {
        printf("1. Add a movie\n2. Rate a movie\n3. Print all movies\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter movie title: ");
                scanf("%s", movies[MOVIE_SIZE - 1].title);
                break;
            case 2:
                printf("Enter movie rating (1-5): ");
                scanf("%d", &movies[MOVIE_SIZE - 1].rating[rand() % RATING_SIZE]);
                break;
            case 3:
                for (int i = 0; i < MOVIE_SIZE; i++) {
                    if (movies[i].title[0]!= '\0') {
                        print_movie(&movies[i]);
                    }
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (1);

    return 0;
}