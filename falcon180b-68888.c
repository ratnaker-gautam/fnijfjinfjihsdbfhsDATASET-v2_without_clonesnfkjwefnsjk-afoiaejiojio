//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RANDOM_MAX 100 // Maximum value for random number

// Function to generate a random number between min and max (inclusive)
int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to display a medieval-style message
void display_medieval_message(char* message) {
    printf("\n");
    printf("~~~ %s ~~~\n", message);
    printf("\n");
}

// Function to display the movie rating
void display_movie_rating(int rating) {
    switch (rating) {
        case 1:
            printf("Thou hast created a most foul and wretched film!\n");
            break;
        case 2:
            printf("Thy film is passable, but lacking in substance.\n");
            break;
        case 3:
            printf("Thy film is entertaining and well-crafted.\n");
            break;
        case 4:
            printf("Thou hast created a masterpiece of cinema!\n");
            break;
        default:
            printf("An error hath occurred in the rating system.\n");
            break;
    }
}

int main() {
    int rating;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate a random movie rating between 1 and 4
    rating = generate_random_number(1, 4);

    // Display the movie rating in a medieval style
    display_medieval_message("The Rating of Thy Film");
    display_movie_rating(rating);

    return 0;
}