//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// Let's declare some bitwise functions for our comedians
#define COMEDIAN_MASK 0xF // 0b00001111 - because we can only handle 4 comedians' personalities
#define JOKE_MASK 0x3 // 0b00000011 - each joke can only be one of two types

// Bitwise Operations
int addJoke(int comedian, int joke) {
    return (comedian | joke); // Add a joke to a comedian's set
}

int removeJoke(int comedian, int joke) {
    return (comedian & ~joke); // Remove a specific joke
}

int shiftFunny(int comedian) {
    return (comedian << 1); // Shift comedians up a level on funniness
}

void printPersonality(int comedian) {
    switch(comedian & COMEDIAN_MASK) {
        case 0: 
            printf("This comedian is a Classic Cringe!\n");
            break;
        case 1: 
            printf("This comedian is an Outrageous Punster!\n");
            break;
        case 2: 
            printf("This comedian is a Quirky Sarcast!\n");
            break;
        case 3: 
            printf("This comedian is a Witty One-Liner!\n");
            break;
        case 4: 
            printf("This comedian is a Silly Goose!\n");
            break;
        case 5: 
            printf("This comedian is a Dark Humorist!\n");
            break;
        case 6: 
            printf("This comedian is a Social Commentator!\n");
            break;
        case 7: 
            printf("This comedian is an Impersonator!\n");
            break;
        case 8: 
            printf("This comedian is a Nerdy Geek!\n");
            break;
        case 9: 
            printf("This comedian is a Kooky Storyteller!\n");
            break;
        case 10: 
            printf("This comedian is a Daring Insulter!\n");
            break;
        case 11: 
            printf("This comedian is a Random Fact Spreader!\n");
            break;
        case 12: 
            printf("This comedian is a Slapstick Genius!\n");
            break;
        case 13: 
            printf("This comedian is a Sassy Diva!\n");
            break;
        case 14: 
            printf("This comedian is a Philosophical Thinker!\n");
            break;
        case 15: 
            printf("This comedian is a Meta Comedian!\n");
            break;
        default: 
            printf("Unknown comedian type! Send help!\n");
    }
}

void printJokes(int comedian) {
    if (comedian & JOKE_MASK) {
        printf("This comedian has come up with a hilarious joke!\n");
    } else {
        printf("This comedian is still working on their material...\n");
    }
}

int main() {
    printf("Welcome to The Bitwise Comedy Club!\n");
    
    // Let's create a lazy comedian
    int comedian1 = 0b0001;  // Classic Cringe
    int jokester = 0b0001;   // Joke type 1
    
    printPersonality(comedian1);
    printJokes(comedian1);

    // Time for our comedian to deliver some jokes!
    comedian1 = addJoke(comedian1, jokester);
    
    printf("After delivering jokes:\n");
    printJokes(comedian1);

    // Shift the comedian's funniness!
    comedian1 = shiftFunny(comedian1);
    printf("Comedian after being funnier:\n");
    printPersonality(comedian1);
    printJokes(comedian1);

    // Oh no! The comedian misplaced some jokes!
    comedian1 = removeJoke(comedian1, jokester);
    printf("After removing a joke:\n");
    printJokes(comedian1);

    // The night draws to a close...
    printf("Thanks for attending The Bitwise Comedy Club!\n");
    return 0;
}