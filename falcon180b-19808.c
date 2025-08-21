//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the frequency of a word in a sentence
int count_word(char* sentence, char* word) {
    int count = 0;
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        if (strcmp(token, word) == 0) {
            count++;
        }
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to read the log file and count the frequency of each word
void analyze_log_file(FILE* log_file) {
    char sentence[1000];
    char word[100];
    int word_count[26] = {0}; // Assuming only lowercase words

    // Read the log file line by line
    while (fgets(sentence, sizeof(sentence), log_file)!= NULL) {
        // Convert the sentence to lowercase
        for (int i = 0; i < strlen(sentence); i++) {
            sentence[i] = tolower(sentence[i]);
        }

        // Extract each word from the sentence
        char* token = strtok(sentence, " ");
        while (token!= NULL) {
            // Check if the word is a letter (ignoring special characters and numbers)
            if (isalpha(token[0])) {
                // Count the frequency of the word
                int index = token[0] - 'a';
                word_count[index]++;
            }
            token = strtok(NULL, " ");
        }
    }

    // Print the word frequency
    for (int i = 0; i < 26; i++) {
        printf("%c: %d\n", 'a' + i, word_count[i]);
    }
}

int main() {
    FILE* log_file = fopen("log_file.txt", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    analyze_log_file(log_file);

    fclose(log_file);
    return 0;
}