//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Turing-inspired Random Number Generator
int turing_rand(int max) {
    static int seed = 0;
    seed = (seed * 1103515245 + 12345) % 2147483647;
    return seed % max;
}

// Fortune Database
char *fortunes[] = {
    "The early bird gets the worm, but the second mouse gets the cheese.",
    "A fool and his money are soon parted.",
    "All good things must come to an end.",
    "Better to be safe than sorry.",
    "Curiosity killed the cat, but satisfaction brought it back.",
    "Don't put all your eggs in one basket.",
    "Every cloud has a silver lining.",
    "Fortune favors the bold.",
    "He who hesitates is lost.",
    "If at first you don't succeed, try, try again.",
    "It's never too late to learn.",
    "Knowledge is power.",
    "Life is a journey, not a destination.",
    "Love conquers all.",
    "Money can't buy happiness.",
    "No pain, no gain.",
    "Practice makes perfect.",
    "Rome wasn't built in a day.",
    "The best things in life are free.",
    "The future belongs to those who believe in the beauty of their dreams.",
    "The greatest glory in living lies not in never falling, but in rising every time we fall.",
    "The only person you are destined to become is the person you decide to be.",
    "The true measure of a man is not how he stands in moments of comfort and convenience, but how he stands at times of challenge and controversy.",
    "The world is a book and those who do not travel read only one page."
};

// Main Function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Generate a random fortune
    int fortune_index = turing_rand(sizeof(fortunes) / sizeof(char *));
    char *fortune = fortunes[fortune_index];

    // Print the fortune
    printf("Your fortune is: %s\n", fortune);

    return 0;
}