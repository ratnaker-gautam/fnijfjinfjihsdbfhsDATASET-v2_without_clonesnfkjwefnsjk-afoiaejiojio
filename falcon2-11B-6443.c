//Falcon2-11B DATASET v1.0 Category: Movie Rating System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the rating types
#define RATING_POOR 1
#define RATING_OK 2
#define RATING_GOOD 3
#define RATING_EXCELLENT 4

// Define the rating scores
#define POOR 1
#define OK 2
#define GOOD 3
#define EXCELLENT 4

// Function to generate a random rating
int generateRating() {
    srand(time(NULL));
    int rating = rand() % 4;
    return rating;
}

// Function to display the rating
void displayRating(int rating) {
    switch (rating) {
        case RATING_POOR:
            printf("Sorry, but your movie rating is %d.", POOR);
            break;
        case RATING_OK:
            printf("Your movie rating is %d.", OK);
            break;
        case RATING_GOOD:
            printf("Your movie rating is %d.", GOOD);
            break;
        case RATING_EXCELLENT:
            printf("Your movie rating is %d.", EXCELLENT);
            break;
        default:
            printf("Invalid rating.");
            break;
    }
}

// Function to main program
int main() {
    int rating = generateRating();
    displayRating(rating);
    return 0;
}