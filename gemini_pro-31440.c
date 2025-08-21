//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare our heart-shaped distance function
int levenshtein_distance(char *str1, char *str2);

int main()
{
    // Set the stage for our romantic calculation
    char *your_name = "My Dearest Love";
    char *my_name = "Your Eternal Admirer";

    // Measure the distance between our hearts
    int distance = levenshtein_distance(your_name, my_name);

    // Craft a poetic response based on the distance
    printf("Oh, my heart's echo, whose name I whisper soft,\n");
    printf("The distance between our souls, a tapestry's loft.\n");
    printf("Through the strands of time, our words intertwine,\n");
    printf("Like ivy climbing, seeking a celestial shrine.\n");

    if (distance == 0) {
        printf("Our names entwined, as if by destiny's grace,\n");
        printf("A perfect match, our souls embracing space.\n");
    }
    else if (distance < 4) {
        printf("The distance whispers tales of love's embrace,\n");
        printf("A gentle breeze that gently fans our face.\n");
    }
    else if (distance < 8) {
        printf("Through valleys deep, our hearts may wander wide,\n");
        printf("But love's flame flickers, unwavering by our side.\n");
    }
    else {
        printf("Though distance tries to part our paths astray,\n");
        printf("Our love's resilience conquers every fray.\n");
    }

    printf("So let the distance be our guiding star,\n");
    printf("Drawing us closer, near and far.\n");

    return 0;
}

// Our heart-shaped distance algorithm
int levenshtein_distance(char *str1, char *str2)
{
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    // Create a matrix to store the distances
    int matrix[len1 + 1][len2 + 1];

    // Initialize the first row and column
    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    // Calculate the distances
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;
            matrix[i][j] = fmin(fmin(matrix[i - 1][j] + 1, matrix[i][j - 1] + 1), matrix[i - 1][j - 1] + cost);
        }
    }

    // Return the distance
    return matrix[len1][len2];
}