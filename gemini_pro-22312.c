//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: funny
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// Array of fortunes
char *fortunes[] = {
    "You will find a large sum of money today.",
    "You will meet a new friend who will change your life.",
    "You will have a lucky day tomorrow.",
    "You will get a promotion at work next week.",
    "You will win a lottery next month.",
    "You will find true love next year.",
    "You will live a long and happy life.",
    "You will die alone and forgotten.",
    "You will be reincarnated as a cat.",
    "You will be eaten by a shark.",
    "You will be struck by lightning.",
    "You will be hit by a bus.",
    "You will be kidnapped by aliens.",
    "You will be eaten by a zombie.",
    "You will be the next president of the United States.",
    "You will be the next Bill Gates.",
    "You will be the next Elon Musk.",
    "You will be the next Steve Jobs.",
    "You will be the next Mark Zuckerberg.",
    "You will be the next Jeff Bezos.",
    "You will be the next Warren Buffett.",
    "You will be the next Oprah Winfrey.",
    "You will be the next Beyoncé.",
    "You will be the next Taylor Swift.",
    "You will be the next Justin Bieber.",
    "You will be the next Ariana Grande.",
    "You will be the next Billie Eilish.",
    "You will be the next Olivia Rodrigo.",
    "You will be the next Conan Gray.",
    "You will be the next Machine Gun Kelly.",
    "You will be the next Lil Nas X.",
    "You will be the next Doja Cat.",
    "You will be the next Megan Thee Stallion.",
    "You will be the next Cardi B.",
    "You will be the next Nicki Minaj.",
    "You will be the next Drake.",
    "You will be the next Kanye West.",
    "You will be the next Travis Scott.",
    "You will be the next Post Malone.",
    "You will be the next Ed Sheeran.",
    "You will be the next Harry Styles.",
    "You will be the next Zayn Malik.",
    "You will be the next Niall Horan.",
    "You will be the next Louis Tomlinson.",
    "You will be the next Liam Payne."
};

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Get a random fortune
    int index = rand() % (sizeof(fortunes) / sizeof(char *));
    char *fortune = fortunes[index];

    // Print the fortune
    printf("%s\n", fortune);

    return 0;
}