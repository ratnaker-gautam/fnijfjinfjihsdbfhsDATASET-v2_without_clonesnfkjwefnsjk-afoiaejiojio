//MISTRAL-7B DATASET v1.0 Category: Movie Rating System ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void main() {
    char title[100];
    int numActors, runtime, movieScore;

    printf("\n==============================================================\n");
    printf("=== Welcome to the Cinematic Masterpiece Scorer (CMS) ===\n");
    printf("==============================================================\n\n");

    printf("Enter the movie title: ");
    fgets(title, sizeof(title), stdin);
    title[strlen(title) - 1] = '\0'; // Remove newline character

    // Check for bonus points
    if (strchr(title, ' ') && (strchr(title, ' ') > strchr(title, ' '))) {
        if (strncmp(title, "The", 3) || strncmp(title, "A", 1)) {
            printf("Title does not qualify for bonus points.\n");
        } else {
            movieScore = 2;
        }
    } else {
        movieScore = 0;
    }

    printf("Enter the number of actors: ");
    scanf("%d", &numActors);

    movieScore += numActors * 5;

    printf("Enter the total runtime in minutes: ");
    scanf("%d", &runtime);

    movieScore += runtime / 30;

    if (numActors > 5) {
        movieScore += 10;
    }

    printf("\nMovie Title: %s\n", title);
    printf("Number of Actors: %d\n", numActors);
    printf("Total Runtime: %d minutes\n", runtime);
    printf("Movie Score: %d\n", movieScore);

    printf("\n==============================================================\n");
    printf("=== Thank you for using the Cinematic Masterpiece Scorer (CMS) ===\n");
    printf("==============================================================\n");
}