//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 50

typedef struct {
    char *english;
    char *alien;
} DictionaryEntry;

const DictionaryEntry dictionary[DICTIONARY_SIZE] = {
    {"hello", "zorp"},
    {"world", "glok"},
    {"this", "vree"},
    {"is", "noog"},
    {"a", "eeb"},
    {"test", "frip"},
    {"program", "bloop"},
    {"alien", "flarn"},
    {"language", "fribber"},
    {"translator", "gloob"},
    {"goodbye", "womp"},
    {"please", "yibb"},
    {"thank", "klink"},
    {"yes", "zor"},
    {"no", "bil"},
    {"friend", "bamboo"},
    {"love", "murf"},
    {"help", "bilby"},
    {"come", "snoof"},
    {"go", "yark"},
    {"eat", "glomp"},
    {"drink", "flooft"},
    {"happy", "xyn"},
    {"sad", "gronk"},
    {"beautiful", "peehs"},
    {"code", "mimpa"},
    {"simple", "truz"},
    {"complex", "worp"},
    {"solution", "drim"},
    {"error", "snarg"},
    {"input", "flips"},
    {"output", "bloff"},
    {"run", "zick"},
    {"compile", "Jin"},
    {"execute", "boop"},
    {"fun", "zappy"},
    {"challenge", "glitch"},
    {"success", "wizzle"},
    {"failure", "graft"},
    {"testcase", "zibble"},
    {"loop", "vorg"},
    {"condition", "skorp"},
    {"function", "bix"},
    {"variable", "cruz"},
    {"array", "swoof"},
    {"string", "flork"},
    {"integer", "zaw"},
    {"float", "bizzle"},
    {"debug", "glap"},
    {"build", "frozz"},
    {"commit", "griffer"},
    {"branch", "sner"},
    {"merge", "bobble"},
    {"repository", "wiggle"},
};

char* translate_to_alien(const char *english) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcasecmp(english, dictionary[i].english) == 0) {
            return dictionary[i].alien;
        }
    }
    return NULL; // if no translation is found
}

void translate_sentence(const char *input) {
    char *token;
    char *sentence = strdup(input); // Duplicate given sentence
    char *delimiters = " ,.!?;";
    
    token = strtok(sentence, delimiters);
    while (token != NULL) {
        char *translation = translate_to_alien(token);
        if (translation != NULL) {
            printf("%s ", translation);
        } else {
            printf("%s ", token); // Print the original word if no translation found
        }
        token = strtok(NULL, delimiters);
    }
    free(sentence); // Free the duplicated string
}

int main() {
    char input[MAX_WORD_LENGTH * 10];
    
    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English (or type 'exit' to quit): \n");
    
    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from fgets
        char *newline = strchr(input, '\n');
        if (newline) {
            *newline = '\0';
        }
        
        // Check for exit command
        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        printf("Translated to Alien language: ");
        translate_sentence(input);
        printf("\n");
    }
    
    return 0;
}