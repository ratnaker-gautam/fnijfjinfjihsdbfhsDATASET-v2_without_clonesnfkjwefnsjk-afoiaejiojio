//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Transformation of letters into a surreal dance of characters
char *magic_words[] = {
    "effervescent", "whimsical", "labyrinthine", "jubilant", 
    "serendipity", "quixotic", "phantasmagoria", "translucent"
};

// The dictionary which will help catch the faeries of discord
#define DICTIONARY_SIZE (sizeof(magic_words) / sizeof(magic_words[0]))

// Function to perform a dance of spell checking
int surreal_spell_check(const char *word) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(word, magic_words[i]) == 0) {
            return 1; // Found the word in the magical realm
        }
    }
    return 0; // No matches found, the faerie has eluded us
}

// A whimsical structure to represent a sentence
struct Sentence {
    char text[256];
};

// The orchestra of words that we will conduct
struct Sentence create_sentence() {
    struct Sentence sentence;
    memset(sentence.text, 0, sizeof(sentence.text));
    return sentence;
}

// A function for ecstasy; it will listen to the whispers of the input
void listen_to_the_words(struct Sentence *sentence) {
    printf("Behold! Speak your mind (limit 255 characters): ");
    fgets(sentence->text, sizeof(sentence->text), stdin);
    // Remove newline character if present
    sentence->text[strcspn(sentence->text, "\n")] = 0;
}

// The painter's palette of the spell checker; where colors awaken
void magical_canvas(struct Sentence *sentence) {
    char *token = strtok(sentence->text, " ");
    printf("In the garden of words, let us flourish:\n");
    
    while (token != NULL) {
        if (surreal_spell_check(token)) {
            printf("🌼 %s - A true gem! 🌼\n", token);
        } else {
            printf("❌ %s - Alas, a word in the shadows! ❌\n", token);
        }
        token = strtok(NULL, " ");
    }
}

// The sun rises, bringing forth color, as destiny dances in the sky
int main() {
    struct Sentence my_sentence = create_sentence();
    listen_to_the_words(&my_sentence);
    magical_canvas(&my_sentence);
    
    printf("As the last sunbeam fades, thank you for this surreal journey! ✨\n");
    return 0;
}