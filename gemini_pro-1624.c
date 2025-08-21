//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Dynamically allocate a string
char *allocString(int size) {
    char *str = (char *)malloc(size * sizeof(char));
    if (str == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for string.");
        exit(EXIT_FAILURE);
    }
    return str;
}

// Free the memory allocated for a string
void freeString(char *str) {
    if (str != NULL) {
        free(str);
    }
}

// Read a line of text from the user
char *readLine() {
    char *line = NULL;
    size_t len = 0;
    getline(&line, &len, stdin);
    return line;
}

// Tokenize a line of text into an array of words
char **tokenize(char *line, char *delim) {
    char **tokens = NULL;
    char *token = strtok(line, delim);
    int i = 0;
    while (token != NULL) {
        tokens = (char **)realloc(tokens, (i + 1) * sizeof(char *));
        tokens[i++] = token;
        token = strtok(NULL, delim);
    }
    return tokens;
}

// Print an array of words
void printTokens(char **tokens) {
    int i = 0;
    while (tokens[i] != NULL) {
        printf("%s ", tokens[i++]);
    }
    printf("\n");
}

// Count the number of words in a line of text
int countWords(char *line) {
    char **tokens = tokenize(line, " ");
    int count = 0;
    while (tokens[count] != NULL) {
        count++;
    }
    freeTokens(tokens);
    return count;
}

// Find the longest word in a line of text
char *findLongestWord(char *line) {
    char **tokens = tokenize(line, " ");
    char *longest = tokens[0];
    int i = 1;
    while (tokens[i] != NULL) {
        if (strlen(tokens[i]) > strlen(longest)) {
            longest = tokens[i];
        }
        i++;
    }
    freeTokens(tokens);
    return longest;
}

// Free the memory allocated for an array of words
void freeTokens(char **tokens) {
    int i = 0;
    while (tokens[i] != NULL) {
        freeString(tokens[i++]);
    }
    free(tokens);
}

int main() {
    // Get a line of text from the user
    char *line = readLine();

    // Tokenize the line of text into an array of words
    char **tokens = tokenize(line, " ");

    // Print the array of words
    printTokens(tokens);

    // Count the number of words in the line of text
    int count = countWords(line);
    printf("Number of words: %d\n", count);

    // Find the longest word in the line of text
    char *longest = findLongestWord(line);
    printf("Longest word: %s\n", longest);

    // Free the memory allocated for the line of text
    freeString(line);

    // Free the memory allocated for the array of words
    freeTokens(tokens);

    return 0;
}