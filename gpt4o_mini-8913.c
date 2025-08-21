//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_LENGTH 500

// Function prototypes
void surreal_speak(const char *input, char *output);
void sprinkle_classic_references(char *output);
void dance_with_words(char *output);
int random_number(int min, int max);

// Main function - The Surrealist Summarizer
int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the Surrealist Text Summarizer!\n");
    printf("Enter your text (max %d characters):\n", MAX_LENGTH);
    fgets(input, sizeof(input), stdin);

    // Analyze the input for surreal characteristics
    surreal_speak(input, output);
    
    printf("\nAnd now, a snippet of surrealism:\n");
    printf("%s\n", output);
    
    return 0;
}

// The Surrealist Speech Function
void surreal_speak(const char *input, char *output) {
    char *words[MAX_WORDS];
    int word_count = 0;

    // Tokenize input into words
    char *token = strtok(strdup(input), " \n");
    while (token != NULL && word_count < MAX_WORDS) {
        words[word_count++] = token;
        token = strtok(NULL, " \n");
    }

    // Create a surreal output
    memset(output, 0, MAX_LENGTH);
    
    for (int i = 0; i < word_count; i++) {
        if (random_number(0, 1)) {
            // Magical transformation of words
            strcat(output, words[i]);
            strcat(output, " ");
        } else {
            // Dissonant metamorphosis
            strcat(output, "[");
            strcat(output, words[i]);
            strcat(output, "] ");
        }

        if (i % 5 == 0 && i != 0) {
            // Sprinkle a classic reference in the mix
            sprinkle_classic_references(output);
        }
    }

    // Add a final flourish with the dance of words
    dance_with_words(output);
}

// Function to sprinkle classic references
void sprinkle_classic_references(char *output) {
    const char *references[] = {
        "Lemonade in the sky",
        "A cat wearing a hat",
        "Marble rivers collide",
        "Twilight of the beetroot",
        "Crimson whispering shadows"
    };
    int index = random_number(0, sizeof(references) / sizeof(references[0]) - 1);
    strcat(output, references[index]);
    strcat(output, ", ");
}

// Function to provoke a dance of words
void dance_with_words(char *output) {
    strcat(output, "\nWhere the moonlight drips\nAnd the stars are just specks of ancient dreams...");
}

// Function to generate a random number
int random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}