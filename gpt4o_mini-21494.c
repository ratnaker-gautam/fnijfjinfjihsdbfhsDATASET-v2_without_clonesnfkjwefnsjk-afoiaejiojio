//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 256

typedef struct {
    char* english_word;
    char* alien_word;
} DictionaryEntry;

typedef struct {
    DictionaryEntry entries[DICTIONARY_SIZE];
    int count;
} Dictionary;

void initialize_dictionary(Dictionary* dict) {
    dict->count = 0;
}

void add_entry(Dictionary* dict, const char* english, const char* alien) {
    if (dict->count < DICTIONARY_SIZE) {
        dict->entries[dict->count].english_word = strdup(english);
        dict->entries[dict->count].alien_word = strdup(alien);
        dict->count++;
    } else {
        fprintf(stderr, "Dictionary full! Cannot add more entries.\n");
    }
}

char* translate(Dictionary* dict, const char* english_word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcmp(dict->entries[i].english_word, english_word) == 0) {
            return dict->entries[i].alien_word;
        }
    }
    return NULL; // Word not found
}

void free_dictionary(Dictionary* dict) {
    for (int i = 0; i < dict->count; i++) {
        free(dict->entries[i].english_word);
        free(dict->entries[i].alien_word);
    }
}

void print_dictionary(Dictionary* dict) {
    printf("Current Dictionary Entries:\n");
    for (int i = 0; i < dict->count; i++) {
        printf("English: %s <-> Alien: %s\n", dict->entries[i].english_word, dict->entries[i].alien_word);
    }
}

void translate_sentence(Dictionary* dict, const char* sentence) {
    char buffer[MAX_WORD_LENGTH];
    const char* p = sentence;
    while (*p) {
        int len = 0;
        while (*p && *p != ' ') {
            buffer[len++] = *p++;
        }
        buffer[len] = '\0';
        
        char* alien_word = translate(dict, buffer);
        if (alien_word) {
            printf("%s ", alien_word);
        } else {
            printf("%s ", buffer); // If no translation, keep the original word
        }
        
        while (*p == ' ') p++; // Skip spaces
    }
    printf("\n");
}

int main() {
    Dictionary dict;
    initialize_dictionary(&dict);
    
    add_entry(&dict, "hello", "zorra");
    add_entry(&dict, "world", "fjaldra");
    add_entry(&dict, "translate", "gibberish");
    add_entry(&dict, "program", "wazzle");
    add_entry(&dict, "language", "clorg");
    
    print_dictionary(&dict);
    
    char sentence[512];
    printf("Enter an English sentence to translate (max 512 characters):\n");
    fgets(sentence, sizeof(sentence), stdin);
    
    // Remove newline if exists
    sentence[strcspn(sentence, "\n")] = 0;
    
    printf("Translated Sentence in Alien Language:\n");
    translate_sentence(&dict, sentence);
    
    free_dictionary(&dict);
    return 0;
}