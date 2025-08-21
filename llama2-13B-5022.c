//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

int main() {
    char *text = "The quick brown fox jumps over the lazy dog";
    char *output = "";

    // 1. Reverse the text
    reverse(text, strlen(text));

    // 2. Capitalize each word
    capitalize(text, strlen(text));

    // 3. Replace all vowels with their corresponding numbers
    replace_vowels(text, strlen(text));

    // 4. Add some random words to the text
    add_random_words(text, strlen(text));

    // 5. Generate a random poem using the text
    generate_poem(text, strlen(text));

    // 6. Print the final output
    printf("%s\n", output);

    return 0;
}

// Function to reverse the text
void reverse(char *text, int len) {
    char *temp = text;
    int i, j;

    for (i = 0; i < len / 2; i++) {
        for (j = i; j < len - i; j++) {
            char temp_char = text[j];
            text[j] = text[i];
            text[i] = temp_char;
        }
    }
}

// Function to capitalize each word
void capitalize(char *text, int len) {
    char *word = strtok(text, " ");

    while (word != NULL) {
        int i = 0;

        while (text[i] != ' ' && text[i] != '\0') {
            word[i] = toupper(word[i]);
            i++;
        }

        word[i] = '\0';
        printf("%s\n", word);

        word = strtok(NULL, " ");
    }
}

// Function to replace all vowels with their corresponding numbers
void replace_vowels(char *text, int len) {
    char *vowel_map = "AEIOU";
    char *word = strtok(text, " ");

    while (word != NULL) {
        int i = 0;

        while (word[i] != ' ' && word[i] != '\0') {
            if (strchr(vowel_map, word[i]) != NULL) {
                word[i] = word[i] - 'A' + '0';
            }
            i++;
        }

        word[i] = '\0';
        printf("%s\n", word);

        word = strtok(NULL, " ");
    }
}

// Function to add random words to the text
void add_random_words(char *text, int len) {
    char *random_words[] = {"the", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog"};
    int i, j;

    for (i = 0; i < 5; i++) {
        int random_word_index = rand() % sizeof(random_words) / sizeof(random_words[0]);
        strcat(text, random_words[random_word_index]);
        strcat(text, " ");
    }
}

// Function to generate a random poem using the text
void generate_poem(char *text, int len) {
    int i, j;
    char *word = strtok(text, " ");

    for (i = 0; i < 5; i++) {
        int random_line_index = rand() % 3;
        char *random_line = word;

        for (j = 0; j < len - strlen(random_line); j++) {
            random_line[j] = 'A' + (rand() % 26);
        }

        word = strtok(NULL, " ");
        printf("%s\n", random_line);
    }
}