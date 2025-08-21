//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: calm
// Calmly processing text, one word at a time...

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a function to process each word in the input text
void process_word(char *word) {
    // Take a deep breath and savor the moment...
    printf("Now we are processing: %s\n", word);

    // Check if the word is a palindrome
    if (strcmp(word, word + strlen(word) - 1) == 0) {
        printf("Ah, a palindrome! %s\n", word);
    }

    // Check if the word is a pun
    else if (strstr(word, " pun") != NULL) {
        printf("Pun alert! %s\n", word);
    }

    // Check if the word is a tongue twister
    else if (strstr(word, " twi") != NULL) {
        printf("Tongue twister alert! %s\n", word);
    }

    // Check if the word is a double entendre
    else if (strstr(word, " ent") != NULL) {
        printf("Double entendre detected! %s\n", word);
    }

    // Otherwise, just print the word and move on...
    else {
        printf("%s\n", word);
    }
}

int main() {
    // Read the input text from standard input
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        // Process each word in the line
        char *word = strtok(line, " ");
        while (word != NULL) {
            process_word(word);
            word = strtok(NULL, " ");
        }
    }
    return 0;
}