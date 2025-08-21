//GPT-4o-mini DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A wondrous castle for knights and damsels holding the essence of Levenshtein's spell.
int levenshtein_distance(const char *str1, const char *str2, int len1, int len2) {
    int *d = (int *)malloc((len1 + 1) * (len2 + 1) * sizeof(int));
    if (d == NULL) {
        printf("Alas! Memory allocation failed!\n");
        return -1;
    }

    // Setting the first column and row to reflect the cost of transformations.
    for (int i = 0; i <= len1; i++) {
        d[i * (len2 + 1)] = i; // Cost of deleting from the first string.
    }
    
    for (int j = 0; j <= len2; j++) {
        d[j] = j; // Cost of adding to the second string.
    }

    // The grand spell to calculate the distance.
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;

            // The enchanted way to find minimum cost.
            d[i * (len2 + 1) + j] = fmin(
                fmin(
                    d[(i - 1) * (len2 + 1) + j] + 1, // Deletion
                    d[i * (len2 + 1) + (j - 1)] + 1), // Insertion
                d[(i - 1) * (len2 + 1) + (j - 1)] + cost // Substitution
            );
        }
    }

    int distance = d[len1 * (len2 + 1) + len2];
    free(d); // Releasing the enchanted memory.
    return distance;
}

// A min function to calculate the shards of cost.
int fmin(int a, int b) {
    return a < b ? a : b;
}

// A noble function to present the results of the Levenshtein quest.
void present_results(const char *str1, const char *str2) {
    int distance = levenshtein_distance(str1, str2, strlen(str1), strlen(str2));
    
    printf("In the realm of strings:\n");
    printf("The first string is: \"%s\"\n", str1);
    printf("The second string is: \"%s\"\n", str2);
    
    if (distance >= 0) {
        printf("The Levenshtein distance between these two strings is: %d\n", distance);
    } else {
        printf("An error occurred in the mystical calculations!\n");
    }
}

int main() {
    // Two banners that shall be compared for valor.
    const char *banner1 = "Hail, noble knight!";
    const char *banner2 = "Hail, loyalty knight!";

    present_results(banner1, banner2);

    // An extra challenge set forth for the gallant minds.
    const char *banner3 = "Valiant";
    const char *banner4 = "Vigilant";

    present_results(banner3, banner4);

    return 0;
}