//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_TITLE_LENGTH 50
#define MAX_RATINGS 10

typedef struct {
    char title[MAX_TITLE_LENGTH];
    int ratings[MAX_RATINGS];
    int num_ratings;
} Movie;

void add_rating(Movie* movie, int rating) {
    if (movie->num_ratings < MAX_RATINGS) {
        movie->ratings[movie->num_ratings] = rating;
        movie->num_ratings++;
    } else {
        printf("Maximum number of ratings reached.\n");
    }
}

float calculate_average_rating(Movie* movie) {
    int sum = 0;
    for (int i = 0; i < movie->num_ratings; i++) {
        sum += movie->ratings[i];
    }
    return (float) sum / movie->num_ratings;
}

int main() {
    Movie movies[MAX_MOVIES];
    char title[MAX_TITLE_LENGTH];
    int choice, rating;

    for (int i = 0; i < MAX_MOVIES; i++) {
        strcpy(movies[i].title, "");
        movies[i].num_ratings = 0;
    }

    while (1) {
        printf("1. Rate a movie\n");
        printf("2. Display average rating for a movie\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter movie title: ");
                scanf("%s", title);
                for (int i = 0; i < MAX_MOVIES; i++) {
                    if (strcmp(movies[i].title, title) == 0) {
                        printf("Enter rating: ");
                        scanf("%d", &rating);
                        add_rating(&movies[i], rating);
                        printf("Rating added successfully.\n");
                        break;
                    }
                }
                break;
            case 2:
                printf("Enter movie title: ");
                scanf("%s", title);
                for (int i = 0; i < MAX_MOVIES; i++) {
                    if (strcmp(movies[i].title, title) == 0) {
                        printf("Average rating for %s: %.2f\n", movies[i].title, calculate_average_rating(&movies[i]));
                        break;
                    }
                }
                break;
            case 3:
                printf("Exiting the program...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}