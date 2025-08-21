//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MOVIES 100
#define MAX_RATING 5
#define MAX_NAME 50

struct Movie {
    char name[MAX_NAME];
    int rating;
};

int main() {
    int num_movies, i, j, choice;
    struct Movie movies[MAX_MOVIES];

    // Initialize movies with default values
    for (i = 0; i < MAX_MOVIES; i++) {
        movies[i].rating = 0;
        strcpy(movies[i].name, "N/A");
    }

    // Get number of movies
    printf("Enter the number of movies: ");
    scanf("%d", &num_movies);

    // Get movie names and ratings
    for (i = 0; i < num_movies; i++) {
        printf("Enter movie name: ");
        scanf("%s", movies[i].name);

        printf("Enter movie rating (1-5): ");
        scanf("%d", &movies[i].rating);
    }

    // Display menu
    while (1) {
        printf("\nCyberpunk Movie Rating System\n");
        printf("1. View movie ratings\n");
        printf("2. Add a new movie\n");
        printf("3. Delete a movie\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // View movie ratings
                printf("\nMovie Ratings:\n");
                for (i = 0; i < num_movies; i++) {
                    printf("%s - %d\n", movies[i].name, movies[i].rating);
                }
                break;

            case 2:
                // Add a new movie
                if (num_movies >= MAX_MOVIES) {
                    printf("Maximum number of movies reached.\n");
                } else {
                    printf("Enter movie name: ");
                    scanf("%s", movies[num_movies].name);

                    printf("Enter movie rating (1-5): ");
                    scanf("%d", &movies[num_movies].rating);

                    num_movies++;
                    printf("Movie added successfully.\n");
                }
                break;

            case 3:
                // Delete a movie
                printf("Enter movie name to delete: ");
                scanf("%s", movies[i].name);

                for (j = i + 1; j < num_movies; j++) {
                    strcpy(movies[j - 1].name, movies[j].name);
                    movies[j - 1].rating = movies[j].rating;
                }

                num_movies--;
                printf("Movie deleted successfully.\n");
                break;

            case 4:
                // Exit
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}