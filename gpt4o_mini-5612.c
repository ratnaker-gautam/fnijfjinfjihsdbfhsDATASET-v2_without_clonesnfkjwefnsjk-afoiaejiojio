//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 500

typedef struct {
    char english[MAX_WORD_LENGTH];
    char cat_language[MAX_WORD_LENGTH];
} DictionaryEntry;

typedef struct {
    DictionaryEntry entries[MAX_DICTIONARY_SIZE];
    size_t size;
} Dictionary;

void initialize_dictionary(Dictionary *dict) {
    dict->size = 0;
}

void add_entry(Dictionary *dict, const char *english, const char *cat_language) {
    if (dict->size < MAX_DICTIONARY_SIZE) {
        strncpy(dict->entries[dict->size].english, english, MAX_WORD_LENGTH);
        strncpy(dict->entries[dict->size].cat_language, cat_language, MAX_WORD_LENGTH);
        dict->size++;
    }
}

const char* translate_to_cat(Dictionary *dict, const char *english) {
    for (size_t i = 0; i < dict->size; i++) {
        if (strcmp(dict->entries[i].english, english) == 0) {
            return dict->entries[i].cat_language;
        }
    }
    return "Meow!";  // Default response for untranslatable words
}

void load_dictionary(Dictionary *dict) {
    add_entry(dict, "hello", "meowlo");
    add_entry(dict, "cat", "kat");
    add_entry(dict, "dog", "woofo");
    add_entry(dict, "sherlock", "shermeowck");
    add_entry(dict, "holmes", "holmeow");
    add_entry(dict, "detective", "meowtective");
    add_entry(dict, "mystery", "meowstery");
    add_entry(dict, "case", "meowse");
    add_entry(dict, "friend", "furryend");
    add_entry(dict, "whiskers", "whiskmeows");
    // Add any more entries you desire...
}

void translate_sentence(Dictionary *dict, const char *sentence) {
    char word[MAX_WORD_LENGTH];
    size_t pos = 0, i;
    
    for (i = 0; i <= strlen(sentence); i++) {
        if (isspace(sentence[i]) || sentence[i] == '\0') {
            word[pos] = '\0';
            const char *translation = translate_to_cat(dict, word);
            printf("%s ", translation);
            pos = 0; // Reset position for the next word
        } else {
            word[pos++] = sentence[i];
        }
    }
}

void menu() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("In the style of Sherlock Holmes\n");
    printf("----------------------------------------------------------------------\n");
    printf("Enter a sentence in English, and I shall translate it into Cat Language.\n");
    printf("Type 'exit' to end the program.\n");
}

int main() {
    Dictionary dict;
    initialize_dictionary(&dict);
    load_dictionary(&dict);

    char input[256];
    
    menu();
    
    while (1) {
        printf("\nEnter sentence: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop
        }

        printf("In Cat Language: ");
        translate_sentence(&dict, input);
        printf("\n");
    }
    
    printf("Goodbye! Farewell in Cat Language: Meow-ber, dear friend!\n");
    return 0;
}