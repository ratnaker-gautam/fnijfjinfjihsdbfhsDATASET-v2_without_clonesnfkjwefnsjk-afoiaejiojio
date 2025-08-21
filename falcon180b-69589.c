//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of movies and ratings
#define MAX_MOVIES 100
#define MAX_RATINGS 500

typedef struct {
    char title[50];
    int ratings[MAX_RATINGS];
    int num_ratings;
} Movie;

void add_rating(Movie* movie, int rating) {
    if (movie->num_ratings < MAX_RATINGS) {
        movie->ratings[movie->num_ratings] = rating;
        movie->num_ratings++;
    } else {
        printf("Error: Cannot add more ratings for this movie.\n");
    }
}

int main() {
    int i, j;
    char choice;
    Movie movies[MAX_MOVIES];

    // Initialize all movies to zero ratings
    for (i = 0; i < MAX_MOVIES; i++) {
        movies[i].num_ratings = 0;
    }

    // Main menu loop
    while (1) {
        printf("\nSherlock Holmes' Movie Rating System\n");
        printf("-------------------------------------\n");
        printf("1. Add a new movie\n");
        printf("2. Rate a movie\n");
        printf("3. View movie ratings\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            printf("Enter the title of the new movie: ");
            scanf("%s", movies[0].title);
            printf("Movie added successfully!\n");
            break;

        case '2':
            printf("Enter the title of the movie you want to rate: ");
            scanf("%s", movies[0].title);
            printf("Enter your rating (1-10): ");
            scanf("%d", &movies[0].ratings[0]);
            break;

        case '3':
            printf("\nMovie Ratings:\n");
            printf("%-50s ", "Movie Title");
            printf("%-10s ", "Rating");
            for (i = 0; i < MAX_RATINGS; i++) {
                printf("%d ", movies[0].ratings[i]);
            }
            printf("\n");
            break;

        case '4':
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}