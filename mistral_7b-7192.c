//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: modular
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

// Function to check if a word is in the dictionary
bool is_valid_word(char* word);

// Function to split a string into words
int split_string_into_words(char* str, char words[][WORD_LENGTH]);

// Function to check if an email is spam based on the given rules
bool is_spam(char* email);

int main() {
    char email[100][100];
    char words[MAX_WORDS][WORD_LENGTH];
    int num_emails = 0;

    // Read emails from file
    FILE* file = fopen("emails.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open file\n");
        return 1;
    }

    while (fgets(email[num_emails], sizeof(email[num_emails]), file) != NULL) {
        num_emails++;
    }

    fclose(file);

    // Process each email and print the result
    for (int i = 0; i < num_emails; i++) {
        if (is_spam(email[i])) {
            printf("%s is spam\n", email[i]);
        } else {
            printf("%s is not spam\n", email[i]);
        }
    }

    return 0;
}

bool is_valid_word(char* word) {
    // Check if the word is in the dictionary
    // Implement your dictionary lookup logic here
}

int split_string_into_words(char* str, char words[][WORD_LENGTH]) {
    int num_words = 0;
    char* token = strtok(str, " ");

    while (token != NULL) {
        strcpy(words[num_words], token);
        num_words++;
        token = strtok(NULL, " ");
    }

    return num_words;
}

bool is_spam(char* email) {
    bool has_violated_rule = false;
    int num_words = 0;
    char words[MAX_WORDS][WORD_LENGTH];

    // Split the email into words
    num_words = split_string_into_words(email, words);

    // Check each word against the spam detection rules
    for (int i = 0; i < num_words; i++) {
        if (strstr(words[i], "viagra") != NULL || strstr(words[i], "cialis") != NULL) {
            has_violated_rule = true;
            break;
        }

        if (!is_valid_word(words[i])) {
            has_violated_rule = true;
            break;
        }
    }

    // Check if the email contains any URLs
    // Implement URL detection logic here

    return has_violated_rule;
}