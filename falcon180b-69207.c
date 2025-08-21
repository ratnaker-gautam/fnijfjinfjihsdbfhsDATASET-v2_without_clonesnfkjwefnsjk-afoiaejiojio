//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_RATINGS 5

typedef struct {
    char name[50];
    int ratings[MAX_RATINGS];
    int num_ratings;
    float avg_rating;
} movie_t;

void init_movie(movie_t *movie) {
    strcpy(movie->name, "");
    movie->num_ratings = 0;
    movie->avg_rating = 0;
    for (int i = 0; i < MAX_RATINGS; i++) {
        movie->ratings[i] = 0;
    }
}

void add_rating(movie_t *movie, int rating) {
    movie->ratings[movie->num_ratings] = rating;
    movie->num_ratings++;
    movie->avg_rating = (movie->avg_rating * movie->num_ratings + rating) / (movie->num_ratings + 1);
}

void print_movie(movie_t *movie) {
    printf("Movie: %s\n", movie->name);
    printf("Ratings:\n");
    for (int i = 0; i < movie->num_ratings; i++) {
        printf("%d stars\n", movie->ratings[i]);
    }
    printf("Average rating: %.1f stars\n", movie->avg_rating);
}

int main() {
    movie_t movies[MAX_MOVIES];
    for (int i = 0; i < MAX_MOVIES; i++) {
        init_movie(&movies[i]);
    }

    int choice;
    while (1) {
        printf("1. Add a movie\n2. Rate a movie\n3. Print all movies\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter movie name: ");
                scanf("%s", movies[0].name);
                printf("Movie added: %s\n", movies[0].name);
                break;
            case 2:
                printf("Enter movie name: ");
                scanf("%s", movies[0].name);
                printf("Enter rating (0-5 stars): ");
                scanf("%d", &movies[0].ratings[0]);
                add_rating(&movies[0], movies[0].ratings[0]);
                printf("Rating added for %s\n", movies[0].name);
                break;
            case 3:
                for (int i = 0; i < MAX_MOVIES; i++) {
                    print_movie(&movies[i]);
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}