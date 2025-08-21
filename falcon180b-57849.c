//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the grammar for the alien language
#define MAX_RULES 100
struct rule {
    char *input;
    char *output;
};
struct rule rules[MAX_RULES];
int num_rules = 0;

// Function to add a grammar rule
void add_rule(char *input, char *output) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Too many rules.\n");
        exit(1);
    }
    rules[num_rules].input = input;
    rules[num_rules].output = output;
    num_rules++;
}

// Function to print the grammar rules
void print_rules() {
    printf("Grammar rules:\n");
    for (int i = 0; i < num_rules; i++) {
        printf("%s -> %s\n", rules[i].input, rules[i].output);
    }
}

// Function to translate a sentence
void translate_sentence(char *sentence) {
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        bool found_rule = false;
        for (int i = 0; i < num_rules; i++) {
            if (strcmp(token, rules[i].input) == 0) {
                printf("%s", rules[i].output);
                found_rule = true;
                break;
            }
        }
        if (!found_rule) {
            printf("%s", token);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    // Add grammar rules
    add_rule("hello", "salutations");
    add_rule("goodbye", "farewell");
    add_rule("thank you", "gratitude");
    add_rule("please", "request");
    add_rule("yes", "affirmation");
    add_rule("no", "negation");

    // Print grammar rules
    print_rules();

    // Translate sentences
    translate_sentence("hello world");
    translate_sentence("goodbye cruel world");
    translate_sentence("thank you for all the fish");
    translate_sentence("please translate this sentence");
    translate_sentence("yes, I can do that");
    translate_sentence("no, I cannot do that");

    return 0;
}