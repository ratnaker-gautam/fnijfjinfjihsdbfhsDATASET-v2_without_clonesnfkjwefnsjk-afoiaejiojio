//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100

// Function to load romantic words into a dictionary
int load_dictionary(char dict[][MAX_WORD_LENGTH]) {
    // List of romantic words to simulate a dictionary
    const char *romantic_words[] = {
        "love", "affection", "romance", "kiss", "heart", "beloved", 
        "candlelight", "dream", "whisper", "eternal", "commitment", 
        "together", "sweetheart", "desire", "passion", "charm", "poetry",
        "embrace", "couple", "serenade", "fate", "darling", "amore",
        "forever", "adore", "bliss", "enchantment", "soulmate", "devotion"
    };
    
    size_t words_count = sizeof(romantic_words) / sizeof(romantic_words[0]);
    for (size_t i = 0; i < words_count; i++) {
        strcpy(dict[i], romantic_words[i]);
    }
    
    return words_count; // The number of words loaded in the dictionary
}

// Function to check if a word exists in the dictionary
int check_word(const char *word, char dict[][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dict[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to prompt the user for input
void ask_for_input(char *input) {
    printf("In the garden of love, please express your feelings:\n");
    printf("Enter your romantic phrase (max %d characters): ", MAX_WORD_LENGTH);
    fgets(input, MAX_WORD_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

// Function to perform the spell check
void spell_check(const char *phrase, char dict[][MAX_WORD_LENGTH], int dict_size) {
    char *token;
    char phrase_copy[MAX_WORD_LENGTH];
    strcpy(phrase_copy, phrase); // Copy phrase for tokenization

    printf("\nAs we traverse the words of affection, we shall check for errors:\n");
    
    // Extract words from the phrase
    token = strtok(phrase_copy, " ");
    while (token != NULL) {
        if (!check_word(token, dict, dict_size)) {
            printf("Oh darling, the word '%s' seems misplaced in our love story.\n", token);
        } else {
            printf("The word '%s' dances gracefully in our romantic tale.\n", token);
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    char input[MAX_WORD_LENGTH];
    
    printf("Welcome to the spell checker of love!\n");
    
    // Load the dictionary
    int dict_size = load_dictionary(dictionary);
    
    // Prompt the user for input and perform spell checking
    ask_for_input(input);
    
    // Check the spelling of the input string
    spell_check(input, dictionary, dict_size);
    
    printf("\nLet our words of love shine bright, and may every letter resonate with affection!\n");
    
    return 0;
}