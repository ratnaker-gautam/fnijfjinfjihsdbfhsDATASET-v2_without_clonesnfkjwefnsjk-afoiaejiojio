//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// Define the maximum size of a message
#define MAX_MESSAGE_SIZE 1024

// Define the number of features to use
#define NUM_FEATURES 10

// Define the list of features
char *features[] = {
    "URGENT",
    "FREE",
    "$$$",
    "CLICK HERE",
    "LIMITED TIME OFFER",
    "ACT NOW",
    "DON'T MISS OUT",
    "WIN",
    "PRIZE",
    "GUARANTEED"
};

// Define the threshold for classifying a message as spam
#define SPAM_THRESHOLD 0.5

// Define the function to train the spam filter
void train_filter(char *filename) {
    // Open the file containing the training data
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening training data file");
        exit(EXIT_FAILURE);
    }

    // Read the training data
    char line[MAX_MESSAGE_SIZE];
    while (fgets(line, MAX_MESSAGE_SIZE, file) != NULL) {
        // Tokenize the message
        char *tokens[NUM_FEATURES];
        int i = 0;
        char *token = strtok(line, " ");
        while (token != NULL) {
            tokens[i++] = token;
            token = strtok(NULL, " ");
        }

        // Count the number of features that are present in the message
        int num_features = 0;
        for (i = 0; i < NUM_FEATURES; i++) {
            if (strstr(line, features[i]) != NULL) {
                num_features++;
            }
        }

        // Calculate the spam score for the message
        double spam_score = (double)num_features / NUM_FEATURES;

        // Print the message and its spam score
        printf("%s: %.2f\n", line, spam_score);
    }

    // Close the file
    fclose(file);
}

// Define the function to classify a message as spam or not spam
int classify_message(char *message) {
    // Tokenize the message
    char *tokens[NUM_FEATURES];
    int i = 0;
    char *token = strtok(message, " ");
    while (token != NULL) {
        tokens[i++] = token;
        token = strtok(NULL, " ");
    }

    // Count the number of features that are present in the message
    int num_features = 0;
    for (i = 0; i < NUM_FEATURES; i++) {
        if (strstr(message, features[i]) != NULL) {
            num_features++;
        }
    }

    // Calculate the spam score for the message
    double spam_score = (double)num_features / NUM_FEATURES;

    // Return whether the message is spam or not spam
    return spam_score >= SPAM_THRESHOLD;
}

// Define the main function
int main(int argc, char **argv) {
    // Check if the user has provided a training data file
    if (argc != 2) {
        printf("Usage: %s <training data file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Train the spam filter
    train_filter(argv[1]);

    // Get the message to classify from the user
    char message[MAX_MESSAGE_SIZE];
    printf("Enter a message to classify: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);

    // Classify the message
    int is_spam = classify_message(message);

    // Print the result
    if (is_spam) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}