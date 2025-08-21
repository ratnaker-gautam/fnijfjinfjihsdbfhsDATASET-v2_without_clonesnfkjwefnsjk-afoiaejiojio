//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEN 10
#define RANGE 50

// Function to generate random number
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate random movie rating
int rand_rating(void) {
    int rating = rand_num(1, 5);
    return rating;
}

// Function to display movie rating
void display_rating(int rating) {
    switch(rating) {
        case 1:
            printf("Terrible\n");
            break;
        case 2:
            printf("Bad\n");
            break;
        case 3:
            printf("Average\n");
            break;
        case 4:
            printf("Good\n");
            break;
        case 5:
            printf("Excellent\n");
            break;
        default:
            printf("Invalid rating\n");
            break;
    }
}

int main() {
    int rating;
    int total_movies = rand_num(1, 10);
    int count = 0;
    int sum = 0;

    printf("Movie Rating System\n");
    printf("====================\n");
    printf("Total Movies: %d\n", total_movies);

    for (int i = 1; i <= total_movies; i++) {
        rating = rand_rating();
        sum += rating;
        display_rating(rating);
        count++;

        if (count % 5 == 0) {
            printf("\n");
        }
    }

    printf("\n");
    printf("Average Rating: %.2f\n", (float) sum / total_movies);

    return 0;
}