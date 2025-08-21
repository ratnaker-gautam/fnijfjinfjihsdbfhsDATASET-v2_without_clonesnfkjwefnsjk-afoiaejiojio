//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to remove whitespace from a string
void remove_whitespace(char *str) {
    int i = 0;
    int j = 0;
    while (str[i]) {
        if (!isspace(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }
    str[j] = '\0';
}

// Function to count the number of words in a string
int count_words(char *str) {
    int count = 0;
    char *word = strtok(str, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to calculate the movie rating
int calculate_rating(int positive, int negative, int neutral) {
    int total = positive + negative + neutral;
    if (total == 0) {
        return 0;
    }
    return (positive * 2 + neutral) / total;
}

int main() {
    char input[1000];
    char *token;
    int positive = 0;
    int negative = 0;
    int neutral = 0;

    // Prompt the user for input
    printf("Enter a movie review: ");
    fgets(input, sizeof(input), stdin);

    // Remove whitespace from the input
    remove_whitespace(input);

    // Count the number of words in the input
    int num_words = count_words(input);

    // Tokenize the input
    token = strtok(input, " ");
    while (token!= NULL) {
        if (strcmp(token, "good") == 0 || strcmp(token, "great") == 0 || strcmp(token, "excellent") == 0) {
            positive++;
        } else if (strcmp(token, "bad") == 0 || strcmp(token, "terrible") == 0 || strcmp(token, "awful") == 0) {
            negative++;
        } else {
            neutral++;
        }
        token = strtok(NULL, " ");
    }

    // Calculate the movie rating
    int rating = calculate_rating(positive, negative, neutral);

    // Print the movie rating
    printf("Movie rating: %d\n", rating);

    return 0;
}