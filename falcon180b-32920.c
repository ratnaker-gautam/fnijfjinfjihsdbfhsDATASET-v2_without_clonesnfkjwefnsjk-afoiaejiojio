//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is numeric
int isNumeric(char *str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (!isdigit(str[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to get user input for movie rating
int getRating(char *movieName) {
    int rating = 0;
    char ratingStr[10];
    printf("Enter rating for %s (1-10): ", movieName);
    fgets(ratingStr, 10, stdin);
    if (isNumeric(ratingStr)) {
        rating = atoi(ratingStr);
    } else {
        printf("Invalid input. Please enter a numeric rating.\n");
        return 0;
    }
    return rating;
}

// Function to print movie ratings
void printRatings(char *movies[], int ratings[], int numMovies) {
    printf("\nMovie Ratings:\n");
    for (int i = 0; i < numMovies; i++) {
        printf("%s - %d\n", movies[i], ratings[i]);
    }
}

int main() {
    char movies[5][50] = {"The Shawshank Redemption", "The Godfather", "The Dark Knight", "Pulp Fiction", "Forrest Gump"};
    int ratings[5] = {0};
    int numMovies = 5;

    // Get ratings for each movie
    for (int i = 0; i < numMovies; i++) {
        ratings[i] = getRating(movies[i]);
    }

    // Print movie ratings
    printRatings(movies, ratings, numMovies);

    return 0;
}