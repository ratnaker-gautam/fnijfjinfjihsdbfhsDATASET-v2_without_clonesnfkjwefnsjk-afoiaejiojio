//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LEN 1024
#define MIN_STR_LEN 1

// Generate a random string
void generate_random_string(char *str) {
    srand(time(NULL));
    int len = MIN_STR_LEN + (rand() % (MAX_STR_LEN - MIN_STR_LEN + 1));
    for (int i = 0; i < len; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    str[len] = '\0';
}

// Calculate the similarity between two strings
double calculate_similarity(char *str1, char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int count = 0;
    for (int i = 0; i < len1; i++) {
        for (int j = 0; j < len2; j++) {
            if (str1[i] == str2[j]) {
                count++;
            }
        }
    }
    return (double)count / (len1 * len2);
}

int main() {
    char str1[MAX_STR_LEN];
    char str2[MAX_STR_LEN];
    char str3[MAX_STR_LEN];

    // Generate three random strings
    generate_random_string(str1);
    generate_random_string(str2);
    generate_random_string(str3);

    // Calculate the similarity between the strings
    double similarity1 = calculate_similarity(str1, str2);
    double similarity2 = calculate_similarity(str1, str3);

    // Print the similarities
    printf("Similarity between %s and %s: %f\n", str1, str2, similarity1);
    printf("Similarity between %s and %s: %f\n", str1, str3, similarity2);

    return 0;
}