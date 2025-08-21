//MISTRAL-7B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: medieval
#include <stdio.h>
#include <string.h>

// Medieval scribe's name
#define AUTHOR "Brother Alcuin of the Abbey of St. Gall"

// Function to calculate the Levenshtein distance between two strings
int levenshtein_distance(char *str1, char *str2, int length1, int length2) {
    int matrix[length1 + 1][length2 + 1];
    int i, j, cost, min;

    // Initialize matrix with zeros
    for (i = 0; i <= length1; i++) {
        for (j = 0; j <= length2; j++) {
            matrix[i][j] = i;
        }
    }

    // Fill in the rest of the matrix
    for (i = 1; i <= length1; i++) {
        for (j = 1; j <= length2; j++) {
            cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;
            min = matrix[i - 1][j] + 1;
            if (min > matrix[i][j - 1] + 1) {
                min = matrix[i][j - 1] + 1;
            }
            if (min > matrix[i - 1][j] + cost) {
                min = matrix[i - 1][j] + cost;
            }
            matrix[i][j] = min;
        }
    }

    return matrix[length1][length2];
}

int main() {
    // Two strings for calculation
    char str1[100] = "Rosetta";
    char str2[100] = "Stone";

    // Get lengths of the strings
    int length1 = strlen(str1);
    int length2 = strlen(str2);

    // Calculate the Levenshtein distance
    int distance = levenshtein_distance(str1, str2, length1, length2);

    // Print the result
    printf("%s, reverend scribe, pray tell thee this: the distance 'twixt '%s' and '%s' is but %d steps.\n", AUTHOR, str1, str2, distance);

    return 0;
}