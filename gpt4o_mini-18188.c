//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_MOVIES 100
#define NAME_LENGTH 50
#define RATING_COUNT 5

typedef struct {
    char name[NAME_LENGTH];
    int surrealFactor; // 0 to 100
    int absurdityLevel; // 0 to 100
    int flyingFish; // Flying fish can be rated 0 to 5 for surrealism
} Movie;

void initializeMovies(Movie *movies, int *count) {
    const char *titles[] = {
        "Unicorns on Ice",
        "The Last Tomato",
        "Dancing Shadows",
        "Whispers of Electric Moon",
        "The Mirror's Lament"
    };

    srand(time(NULL));
    *count = sizeof(titles) / sizeof(titles[0]);
    
    for (int i = 0; i < *count; i++) {
        strcpy(movies[i].name, titles[i]);
        movies[i].surrealFactor = rand() % 101; // Surreal Factor between 0 and 100
        movies[i].absurdityLevel = rand() % 101; // Absurdity Level between 0 and 100
        movies[i].flyingFish = rand() % 6; // Between 0 and 5
    }
}

void printMovieRating(const Movie movie) {
    const char *flyingFishDescription[] = {
        "None",
        "A single flying fish",
        "A school of fish",
        "A ballet of fish",
        "A whirlpool of fish",
        "An ocean of flying fish"
    };
    
    printf("Movie: %s\n", movie.name);
    printf("Surreal Factor: %d\n", movie.surrealFactor);
    printf("Absurdity Level: %d\n", movie.absurdityLevel);
    printf("Flying Fish: %s\n\n", flyingFishDescription[movie.flyingFish]);
}

void printSurrealRatings(Movie *movies, int count) {
    printf("~ Surreal Movie Ratings ~\n");
    printf("-------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printMovieRating(movies[i]);
    }
    
    printf("-------------------------\n");
}

int main() {
    Movie movies[MAX_MOVIES];
    int movieCount;

    initializeMovies(movies, &movieCount);
    printSurrealRatings(movies, movieCount);

    printf("Choose your surreal escape:\n");
    
    int choice;
    do {
        printf("Enter the number of the movie to relish its essence (1-%d) or 0 to exit: ", movieCount);
        scanf("%d", &choice);

        if (choice > 0 && choice <= movieCount) {
            printf("You chose: %s\n", movies[choice - 1].name);
            printf("Rating it will be designated for your bizarre existence: %d/%d\n\n",
                   movies[choice - 1].surrealFactor + movies[choice - 1].absurdityLevel, RATING_COUNT * 100);
        } else if (choice != 0) {
            printf("In the realm of absurdity, that choice eludes the grasp of reality!\n");
        }

    } while (choice != 0);

    printf("Thank you for traveling through the vortex of surrealism!\n");
    return 0;
}