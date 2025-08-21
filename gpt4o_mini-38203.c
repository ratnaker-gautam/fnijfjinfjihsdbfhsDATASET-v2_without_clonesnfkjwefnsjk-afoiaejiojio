//GPT-4o-mini DATASET v1.0 Category: Movie Rating System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void whisperingRainbows();
void unrulyCrisps();
void catHats();
int magicalSortedList(int stars[], int size);

struct Movie {
    char title[100];
    char director[100];
    float absurdityLevel;
    int popcornConsumed;
};

void surrealistRating(struct Movie movie);

int main() {
    srand(time(0));
    struct Movie movies[5];

    // An array of dreamy movie titles and directors
    const char *movieTitles[] = {
        "The Flying Grapefruit",
        "Ninja Cactus Party",
        "Whispering Shadows",
        "The Last Slice of Pizza",
        "Dancing Robots in Space"
    };
    
    const char *movieDirectors[] = {
        "M. T. Waffle",
        "Funky Smith",
        "A. Bizarre",
        "Lucy Dreams",
        "G. T. Fisherman"
    };

    // Populating movies
    for (int i = 0; i < 5; i++) {
        strcpy(movies[i].title, movieTitles[i]);
        strcpy(movies[i].director, movieDirectors[i]);
        movies[i].absurdityLevel = rand() % 101 / 100.0 * 10; // Level between 0.0 and 10.0
        movies[i].popcornConsumed = rand() % 100; // Random popcorn consumption
    }

    // Your surreal movie rating experience begins
    printf("--- Surrealist Movie Rating System ---\n\n");
    
    // Display and rate each movie
    for (int i = 0; i < 5; i++) {
        surrealistRating(movies[i]);
    }

    printf("\nStep lightly through the petals of your dreams...\n");
    return 0;
}

void surrealistRating(struct Movie movie) {
    printf("Title: %s\n", movie.title);
    printf("Director: %s\n", movie.director);
    printf("Absurdity Level: %.2f\n", movie.absurdityLevel);
    printf("Popcorn Consumed: %d kernels, how exciting!\n", movie.popcornConsumed);

    // Create a whimsical rating
    int rating = (int)(movie.absurdityLevel * 10);
    char * ratingWords[] = {"Dreamless", "Bizarre", "Mystical", "Transcendental", "Phantasmagorical"};

    const char *treeCommentary[] = {
        "The tree whispered backwards!",
        "Clouds rumbled with laughter!",
        "A cherry blossom floated past the popcorn skies!",
        "Cats wore hats in joyous rebellion!"
    };
    
    printf("This movie can be described as: %s\n", ratingWords[rating % 5]);
    
    if (rating > 5) {
        printf("The absurdity holds sway over reality...\n");
        whisperingRainbows();
    } else {
        printf("A soft sigh escapes the souls of the popcorn munchers...\n");
        unrulyCrisps();
    }
    
    catHats();
    printf("-------------------------------------\n");
}

void whisperingRainbows() {
    printf("Whispering rainbows danced upon the horizon, blessing the bewildered viewers.\n");
}

void unrulyCrisps() {
    printf("The crisps turned rogue, performing ballet whilst hidden under the couch...\n");
}

void catHats() {
    printf("A parade of cats wearing flamboyant hats marched in applause of visual disarray!\n");
}

int magicalSortedList(int stars[], int size) {
    // surreal sort - bubble sort in the land of dreams
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (stars[j] > stars[j + 1]) {
                int temp = stars[j];
                stars[j] = stars[j + 1];
                stars[j + 1] = temp;
            }
        }
    }
    return *stars;
}