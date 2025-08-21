//Code Llama-13B DATASET v1.0 Category: Text processing ; Style: scientific
/*
 * Program: text_processing.c
 * Description: A scientific program to perform text processing tasks
 * Author: [Your Name]
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to extract keywords from a given text
void extract_keywords(char *text) {
    char *keywords[] = {"important", "critical", "essential", "crucial", "vital"};
    int num_keywords = sizeof(keywords) / sizeof(char *);

    for (int i = 0; i < num_keywords; i++) {
        if (strstr(text, keywords[i]) != NULL) {
            printf("%s\n", keywords[i]);
        }
    }
}

// Function to count the number of occurrences of a given word in a text
int count_occurrences(char *text, char *word) {
    int count = 0;
    char *ptr = text;

    while ((ptr = strstr(ptr, word)) != NULL) {
        count++;
        ptr += strlen(word);
    }

    return count;
}

// Function to calculate the frequency of a given word in a text
float calculate_frequency(char *text, char *word) {
    int num_occurrences = count_occurrences(text, word);
    int text_length = strlen(text);
    float frequency = (float)num_occurrences / (float)text_length;

    return frequency;
}

// Main function
int main() {
    char text[] = "The quick brown fox jumps over the lazy dog.";
    char word[] = "fox";

    // Extract keywords from the text
    extract_keywords(text);

    // Count the number of occurrences of the word "fox" in the text
    int num_occurrences = count_occurrences(text, word);
    printf("The word %s appears %d times in the text.\n", word, num_occurrences);

    // Calculate the frequency of the word "fox" in the text
    float frequency = calculate_frequency(text, word);
    printf("The frequency of the word %s in the text is %f.\n", word, frequency);

    return 0;
}