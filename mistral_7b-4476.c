//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MOVIES 100
#define MAX_NAME_LEN 50
#define MAX_RATINGS 10

typedef struct {
    char name[MAX_NAME_LEN];
    int total_ratings;
    float avg_rating;
    int ratings[MAX_RATINGS];
} Movie;

void init_movie(Movie *movie, const char *name) {
    strcpy(movie->name, name);
    movie->total_ratings = 0;
    movie->avg_rating = 0.0;
}

void add_rating(Movie *movie, int rating) {
    movie->ratings[movie->total_ratings++] = rating;
    update_avg_rating(movie);
}

void update_avg_rating(Movie *movie) {
    int sum = 0;
    for (int i = 0; i < movie->total_ratings; ++i)
        sum += movie->ratings[i];

    movie->avg_rating = (float)sum / movie->total_ratings;
}

void print_movie(const Movie *movie) {
    printf("%s\n", movie->name);
    printf("Total Ratings: %d\n", movie->total_ratings);
    printf("Average Rating: %.2f\n", movie->avg_rating);
}

int main() {
    Movie movies[MAX_MOVIES];
    char name[MAX_NAME_LEN];
    int choice, rating;

    for (int i = 0; i < MAX_MOVIES; ++i) {
        printf("Enter movie name (or 0 to quit): ");
        scanf("%s", name);
        if (strcmp(name, "0") == 0)
            break;
        init_movie(&movies[i], name);
    }

    while (1) {
        printf("\n1. Rate a movie\n");
        printf("2. Display movie info\n");
        printf("3. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int movie_index;
            printf("Enter movie index: ");
            scanf("%d", &movie_index);
            if (movie_index >= 0 && movie_index < MAX_MOVIES) {
                printf("Enter rating (1-5): ");
                scanf("%d", &rating);
                if (rating >= 1 && rating <= 5) {
                    add_rating(&movies[movie_index], rating);
                    printf("Rating added successfully.\n");
                } else {
                    printf("Invalid rating. Please enter a number between 1 and 5.\n");
                }
            } else {
                printf("Invalid movie index.\n");
            }
        } else if (choice == 2) {
            int movie_index;
            printf("Enter movie index: ");
            scanf("%d", &movie_index);
            if (movie_index >= 0 && movie_index < MAX_MOVIES) {
                print_movie(&movies[movie_index]);
            } else {
                printf("Invalid movie index.\n");
            }
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}