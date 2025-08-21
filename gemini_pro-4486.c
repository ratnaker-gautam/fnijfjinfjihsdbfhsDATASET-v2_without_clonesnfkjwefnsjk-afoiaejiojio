//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Levenshtein distance calculation function
int levenshtein_distance(const char *s1, const char *s2) {
    int m = strlen(s1);
    int n = strlen(s2);

    int **d = malloc((m + 1) * sizeof(int *));
    for (int i = 0; i <= m; i++) {
        d[i] = malloc((n + 1) * sizeof(int));
    }

    // Initialize the first row and column
    for (int i = 0; i <= m; i++) {
        d[i][0] = i;
    }
    for (int j = 1; j <= n; j++) {
        d[0][j] = j;
    }

    // Calculate the Levenshtein distance
    for (int j = 1; j <= n; j++) {
        for (int i = 1; i <= m; i++) {
            if (s1[i - 1] == s2[j - 1]) {
                d[i][j] = d[i - 1][j - 1];
            } else {
                d[i][j] = fmin(fmin(d[i - 1][j], d[i][j - 1]), d[i - 1][j - 1]) + 1;
            }
        }
    }

    // Return the Levenshtein distance
    int result = d[m][n];
    free(d);
    return result;
}

// Thread function to calculate the Levenshtein distance for a pair of strings
void *levenshtein_distance_thread(void *args) {
    // Get the arguments
    char *s1 = ((char **)args)[0];
    char *s2 = ((char **)args)[1];

    // Calculate the Levenshtein distance
    int distance = levenshtein_distance(s1, s2);

    // Return the distance
    return (void *)distance;
}

int main() {
    // Create a thread pool
    pthread_t thread_pool[4];

    // Create a list of string pairs
    char *string_pairs[][2] = {
        {"hello", "world"},
        {"levenshtein", "distance"},
        {"multithreaded", "programming"},
        {"C", "programming"}
    };

    // Create threads to calculate the Levenshtein distance for each pair of strings
    for (int i = 0; i < 4; i++) {
        pthread_create(&thread_pool[i], NULL, levenshtein_distance_thread, (void *)string_pairs[i]);
    }

    // Join the threads
    for (int i = 0; i < 4; i++) {
        int *distance;
        pthread_join(thread_pool[i], (void **)&distance);

        // Print the Levenshtein distance
        printf("Levenshtein distance between \"%s\" and \"%s\": %d\n", string_pairs[i][0], string_pairs[i][1], *distance);
    }

    return 0;
}