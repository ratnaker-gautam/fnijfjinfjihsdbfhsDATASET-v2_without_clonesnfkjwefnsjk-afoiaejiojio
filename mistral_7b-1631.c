//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RATINGS 100
#define MAX_MOVIES 50
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float rating[MAX_RATINGS];
    int num_ratings;
} Movie;

void initialize_movie(Movie *movie, const char *name) {
    strcpy(movie->name, name);
    movie->num_ratings = 0;
}

void add_rating(Movie *movie, float rating) {
    if (movie->num_ratings < MAX_RATINGS) {
        movie->rating[movie->num_ratings] = rating;
        movie->num_ratings++;
    } else {
        printf("Error: Maximum number of ratings reached.\n");
    }
}

float average_rating(const Movie *movie) {
    float sum = 0;
    int i;

    for (i = 0; i < movie->num_ratings; i++) {
        sum += movie->rating[i];
    }

    return sum / movie->num_ratings;
}

int main() {
    Movie movies[MAX_MOVIES];
    char name[MAX_NAME_LENGTH];
    float rating;
    int i, j;

    // Initialize movies
    for (i = 0; i < MAX_MOVIES; i++) {
        printf("Enter name of movie %d: ", i + 1);
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';
        initialize_movie(&movies[i], name);
    }

    // Get ratings
    for (i = 0; i < MAX_MOVIES; i++) {
        for (j = 0; j < MAX_RATINGS; j++) {
            printf("Enter rating for movie %s (%d/%d): ", movies[i].name, j + 1, movies[i].num_ratings + 1);
            scanf("%f", &rating);
            add_rating(&movies[i], rating);
        }
    }

    // Print average ratings
    for (i = 0; i < MAX_MOVIES; i++) {
        printf("\nMovie: %s\n", movies[i].name);
        printf("Average Rating: %.2f\n", average_rating(&movies[i]));
    }

    return 0;
}