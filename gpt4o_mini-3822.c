//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Example Alien Language Dictionary
const char* englishWords[] = {
    "help", "food", "water", "danger", "run", "safe", "friend", "enemy", "yes", "no"
};

const char* alienWords[] = {
    "zqlr", "fxh", "wtr", "dngr", "rn", "sx", "frd", "nmy", "ysh", "nsh"
};

#define DICTIONARY_SIZE (sizeof(englishWords) / sizeof(englishWords[0]))

void translateToAlien(const char* input) {
    char* token;
    char* strCopy = strdup(input);
    token = strtok(strCopy, " ");

    while (token != NULL) {
        int found = 0;
        for (size_t i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcmp(token, englishWords[i]) == 0) {
                printf("%s ", alienWords[i]);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // Untranslated words remain unchanged
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
    free(strCopy);
}

int main() {
    char input[256];
    printf("Post-Apocalyptic Alien Translator\n");
    printf("===================================\n");
    printf("Enter phrase in English (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }
        translateToAlien(input);
    }

    printf("Stay safe, survivor!\n");
    return 0;
}