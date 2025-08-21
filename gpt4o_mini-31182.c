//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the Levenshtein Distance between two strings
int levenshtein_distance(const char *s1, const char *s2) {
    int len_s1 = strlen(s1);
    int len_s2 = strlen(s2);
    int **distance = malloc((len_s1 + 1) * sizeof(int *));
    
    for (int i = 0; i <= len_s1; i++)
        distance[i] = malloc((len_s2 + 1) * sizeof(int));
    
    for (int i = 0; i <= len_s1; i++)
        distance[i][0] = i;
    for (int j = 0; j <= len_s2; j++)
        distance[0][j] = j;
    
    for (int i = 1; i <= len_s1; i++) {
        for (int j = 1; j <= len_s2; j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            distance[i][j] = fmin(fmin(distance[i - 1][j] + 1, distance[i][j - 1] + 1), distance[i - 1][j - 1] + cost);
        }
    }

    int result = distance[len_s1][len_s2];
    
    for (int i = 0; i <= len_s1; i++)
        free(distance[i]);
    free(distance);
    
    return result;
}

// Function to find the closest matches to the search term
void fuzzy_search(char *array[], int size, char *search_term) {
    int closest_distance = 1000; // Arbitrarily large value
    char *closest_matches[size];
    int match_count = 0;

    for (int i = 0; i < size; i++) {
        int distance = levenshtein_distance(array[i], search_term);
        
        if (distance < closest_distance) {
            closest_distance = distance;
            match_count = 1;
            closest_matches[0] = array[i];
        } else if (distance == closest_distance) {
            closest_matches[match_count] = array[i];
            match_count++;
        }
    }

    printf("Closest matches to '%s':\n", search_term);
    for (int i = 0; i < match_count; i++) {
        printf("- %s\n", closest_matches[i]);
    }
}

int main() {
    char *data_set[] = {
        "apple",
        "banana",
        "grape",
        "orange",
        "pineapple",
        "strawberry",
        "watermelon",
        "kiwi"
    };
    int data_size = sizeof(data_set) / sizeof(data_set[0]);

    char search_term[50];

    printf("Enter a search term: ");
    fgets(search_term, sizeof(search_term), stdin);
    search_term[strcspn(search_term, "\n")] = 0; // Remove newline character

    fuzzy_search(data_set, data_size, search_term);

    return 0;
}