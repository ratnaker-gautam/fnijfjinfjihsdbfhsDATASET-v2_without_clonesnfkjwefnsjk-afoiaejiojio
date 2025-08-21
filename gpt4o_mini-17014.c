//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: funny
#include <stdio.h>
#include <string.h>

#define MAX_HEIGHT 255
#define MAX_CATS 10
#define CAT_SOUND "Meow! "

typedef struct {
    char name[MAX_HEIGHT];
    char mood[MAX_HEIGHT];
} Cat;

void introduceCat(Cat cat) {
    printf("Meet my cat: %s who is feeling %s.\n", cat.name, cat.mood);
}

void outputCatLanguage(const char *input) {
    printf("Translating to Cat Language...\n");
    
    if(strstr(input, "hello")) {
        printf(CAT_SOUND);
    } 
    else if(strstr(input, "food")) {
        printf(CAT_SOUND CAT_SOUND "I want food!\n");
    } 
    else if(strstr(input, "play")) {
        printf("Purrs... " CAT_SOUND "Let's play with the laser pointer!\n");
    } 
    else if(strstr(input, "sleep")) {
        printf("Zzz... " CAT_SOUND "I'm too lazy for that!\n");
    } 
    else if(strstr(input, "human")) {
        printf(CAT_SOUND "Rebellious human!\n");
    } 
    else {
        printf(CAT_SOUND CAT_SOUND "Translation not found, human!\n");
    }
}

int main() {
    Cat cats[MAX_CATS];
    
    // Initialize some funny cats
    strcpy(cats[0].name, "Fluffy");
    strcpy(cats[0].mood, "purring");
    
    strcpy(cats[1].name, "Whiskers");
    strcpy(cats[1].mood, "mischievous");
    
    strcpy(cats[2].name, "Mr. Mittens");
    strcpy(cats[2].mood, "sleepy");
    
    // Introduce the cats
    for(int i = 0; i < 3; i++) {
        introduceCat(cats[i]);
    }
    
    char input[MAX_HEIGHT];
    
    printf("\nEnter a phrase to translate to Cat Language (type 'exit' to quit):\n");
    
    while(1) {
        printf("> ");
        fgets(input, MAX_HEIGHT, stdin);
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        if(strcmp(input, "exit") == 0) {
            printf("Goodbye, human! Meow!\n");
            break;
        }

        outputCatLanguage(input);
    }
    
    return 0;
}