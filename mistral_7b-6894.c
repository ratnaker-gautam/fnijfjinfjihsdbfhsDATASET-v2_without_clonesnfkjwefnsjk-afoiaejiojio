//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Alien Language Struct
typedef struct {
    char symbol;
    char* translation;
} AlienSymbol;

// Alien Language Table
AlienSymbol alienTable[] = {
    {'Z', "Greeting"},
    {'X', "Food"},
    {'Y', "Water"},
    {'A', "Sky"},
    {'B', "Earth"},
    {'C', "Sun"},
    {'D', "Moon"},
    {'E', "Star"},
    {'F', "Animal"},
    {'G', "Friend"}
};

int main() {
    char input[100];
    int i;

    printf("Welcome Human, Use our Alien Translator to communicate with us!\n");
    printf("Type your message (in English) and press Enter: \n");

    while (1) {
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "quit") == 0) {
            printf("Goodbye Alien Friends! Have a nice day!\n");
            break;
        }

        for (i = 0; i < 10; i++) {
            size_t len = strlen(input);
            if (len >= 2 && input[0] == alienTable[i].symbol && isalpha(input[len-1])) {
                printf("%s: %s\n", alienTable[i].translation, input+len-1);
                break;
            }
        }

        if (i == 10) {
            printf("Sorry, we don't understand that symbol.\n");
        }
    }

    return 0;
}