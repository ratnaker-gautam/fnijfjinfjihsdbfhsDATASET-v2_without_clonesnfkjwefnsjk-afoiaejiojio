//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STATEMENTS 100
#define MAX_AGENTS 30
#define MAX_LOCATIONS 20
#define MAX_CONSPIRACIES 10

const char *agents[MAX_AGENTS] = {
    "The Illuminati", "The Freemasons", "The Lizard People",
    "The Government", "Big Pharma", "NASA", "The Media",
    "The Rothschilds", "The Knights Templar", "Vampire Squid",
    "The CIA", "The FBI", "Area 51", "The New World Order",
    "Mind Control Scientists", "Evil Corporations", "Hollywood Elites",
    "Ancient Aliens", "5G Corporations", "QAnon",
    "Secret Societies", "The UN", "The Trilateral Commission",
    "The Bilderberg Group", "The Deep State", "The Skull and Bones",
    "The CDC", "Fake News Networks", "The Tech Giants",
    "Cryptocurrency Magnates", "The Silicon Valley Cult"
};

const char *locations[MAX_LOCATIONS] = {
    "Walmart", "The White House", "The Moon", "Area 51", 
    "The Vatican", "Antarctica", "Mars", "The Bermuda Triangle", 
    "Skull Island", "The Pyramids", "Wall Street", "The CIA Headquarters",
    "Roswell", "The Pentagon", "Secret Underground Bases", 
    "The Great Wall of China", "Atlantis", "Hollywood", "The Amazon Jungle",
    "The Eiffel Tower", "The Grand Canyon"
};

const char *conspiracies[MAX_CONSPIRACIES] = {
    "are manipulating the weather using HAARP.",
    "are responsible for the COVID-19 pandemic.",
    "are hiding aliens in plain sight.",
    "control the world economy through secret banks.",
    "are turning the frogs gay with chemicals.",
    "produce artificial food to control population.",
    "develop mind control technology through social media.",
    "created a zombie outbreak cover-up.",
    "are attempting to digitalize your identity.",
    "fund wars to expand their influence."
};

const char *statements[MAX_STATEMENTS] = {
    "The truth is that ", "Have you ever considered that ", 
    "It's believed that ", "Many theorize that ", 
    "Experts suggest that ", "Some individuals claim that ", 
    "It's rumored that ", "Conspiracy theorists argue that ", 
    "It was revealed that ", "Several sources indicate that ", 
    "There are whispers that ", "The evidence suggests that ", 
    "The reality may be that ", "Strangely enough, ",
    "Little do people know, ", "Behind the scenes, ",
    "In the shadows, ", "What they do not tell you is that ",
    "The media fails to reveal that ", "You won't believe it, but ",
    "On the down low, "
};

// Function prototypes
void generateConspiracyTheory();

int main() {
    srand(time(0)); // Seed random number generator
    int numberOfTheories = 5;

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating %d conspiracy theories...\n\n", numberOfTheories);

    for (int i = 0; i < numberOfTheories; i++) {
        generateConspiracyTheory();
        printf("\n");
    }

    return 0;
}

void generateConspiracyTheory() {
    const char *agent = agents[rand() % MAX_AGENTS];
    const char *location = locations[rand() % MAX_LOCATIONS];
    const char *conspiracy = conspiracies[rand() % MAX_CONSPIRACIES];
    const char *statement = statements[rand() % MAX_STATEMENTS];

    printf("%s%s %s at %s.", statement, agent, conspiracy, location);
}