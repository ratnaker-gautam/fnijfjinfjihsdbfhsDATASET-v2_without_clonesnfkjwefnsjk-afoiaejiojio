//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 50
#define MAX_NAME_LENGTH 50
#define MAX_RATING 10

// Movie structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    float rating;
} Movie;

// Function to initialize movie array
void initialize_movies(Movie movies[MAX_MOVIES]) {
    for (int i = 0; i < MAX_MOVIES; i++) {
        strcpy(movies[i].name, "");
        movies[i].rating = 0;
    }
}

int main() {
    Movie movies[MAX_MOVIES];
    int num_movies = 0;
    char command[MAX_NAME_LENGTH];

    // Initialize movies array
    initialize_movies(movies);

    while (1) {
        printf("\nMovie Rating System\n");
        printf("1. Add movie\n");
        printf("2. List movies and average ratings\n");
        printf("3. Quit\n");
        printf("Enter command: ");
        scanf("%s", command);

        if (strcmp(command, "1") == 0) {
            // Add movie
            if (num_movies >= MAX_MOVIES) {
                printf("Maximum number of movies reached.\n");
                continue;
            }

            printf("Enter movie name: ");
            scanf("%s", movies[num_movies].name);
            printf("Enter movie rating (1-10): ");
            scanf("%f", &movies[num_movies].rating);

            num_movies++;
        } else if (strcmp(command, "2") == 0) {
            // List movies and average ratings
            if (num_movies == 0) {
                printf("No movies added yet.\n");
                continue;
            }

            printf("\nMovie List and Average Ratings:\n");
            for (int i = 0; i < num_movies; i++) {
                printf("%s - %.1f\n", movies[i].name, movies[i].rating);
            }

            float total_rating = 0;
            for (int i = 0; i < num_movies; i++) {
                total_rating += movies[i].rating;
            }
            float avg_rating = total_rating / num_movies;
            printf("Average rating: %.1f\n", avg_rating);
        } else if (strcmp(command, "3") == 0) {
            // Quit
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}