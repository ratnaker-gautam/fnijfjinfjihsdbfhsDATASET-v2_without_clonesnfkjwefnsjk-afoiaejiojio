//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_STRING_LENGTH 256

typedef struct {
    char premise[MAX_STRING_LENGTH];
    char *agents[MAX_THEORIES];
    char conclusion[MAX_STRING_LENGTH];
    char *additionalDetails[MAX_THEORIES];
} ConspiracyTheory;

void initConspiracyTheory(ConspiracyTheory *theory, int index) {
    const char *premises[] = {
        "The moon landing was staged",
        "Aliens are living among us",
        "The 5G networks are controlling our minds",
        "The earth is flat and scientists are covering it up",
        "Animals can communicate with secret government agencies",
        "Time travel is real and is being used by world leaders",
        "Vaccines are a form of population control",
        "The pyramids were built by time-traveling humans",
        "The government is in league with the Illuminati",
        "Climate change is a hoax to control the economy"
    };

    const char *agents[][3] = {
        {"NASA", "Hollywood", "The Pentagon"},
        {"Area 51", "Gestures", "The Galactic Federation"},
        {"Telecommunication companies", "The CIA", "The NSA"},
        {"Flat Earth Society", "NASA", "The Psychological Operations Division"},
        {"Animal Control", "The SPCA", "Secret Police"},
        {"Temporal Agencies", "World Leaders", "The Timekeeper's Guild"},
        {"Pharmaceutical Companies", "The Government", "Health Organizations"},
        {"Ancient Architects", "Time Tourists", "The Lost Civilization"},
        {"The Council of Twelve", "Mysterious Utopians", "Ancient Texts"},
        {"Eco-tyrants", "Greedy corporations", "Secret Societies"}
    };

    const char *conclusions[] = {
        "This is a distraction to keep us from the truth.",
        "We must wake up before it's too late.",
        "The real crisis is the concealment of information.",
        "You can't just trust what they say!",
        "Freedom depends on uncovering the truth.",
        "Time is not linear; they control our perception.",
        "We are living in a simulation of their making.",
        "Our entire history is manipulated.",
        "What we know is merely the surface of the illusion.",
        "They are already planning their next move."
    };

    const char *addDetails[] = {
        "Evidence will be provided soon.",
        "Sources are buried under layers of deception.",
        "Trust no one, especially the mainstream media.",
        "Follow the money to discover the truth.",
        "Keep your senses sharp; signs are everywhere.",
        "A digital revolution is emerging to challenge them.",
        "When the truth comes out, the fallout will be massive.",
        "Join the movement before it's too late.",
        "Speak up; your voice matters.",
        "History will judge us by our actions, not our passivity."
    };

    // Populate theory based on the index
    strcpy(theory->premise, premises[index]);
    for (int i = 0; i < 3; i++) {
        theory->agents[i] = agents[index][i];
    }
    strcpy(theory->conclusion, conclusions[index]);
    for (int i = 0; i < 3; i++) {
        theory->additionalDetails[i] = addDetails[i];
    }
}

void printConspiracyTheory(ConspiracyTheory *theory) {
    printf("Premise: %s\n", theory->premise);
    printf("Agents involved:\n");
    for (int i = 0; theory->agents[i] != NULL; i++) {
        printf("  - %s\n", theory->agents[i]);
    }
    printf("Conclusion: %s\n", theory->conclusion);
    printf("Additional Details:\n");
    for (int i = 0; theory->additionalDetails[i] != NULL; i++) {
        printf("  - %s\n", theory->additionalDetails[i]);
    }
    printf("---------------------------------------------------\n");
}

int main() {
    srand(time(NULL));
    ConspiracyTheory theories[MAX_THEORIES];

    // Initialize conspiracy theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        initConspiracyTheory(&theories[i], i);
    }

    // Generate a random conspiracy theory
    int randomIndex = rand() % MAX_THEORIES;
    printf("Welcome to the Conspiracy Theory Generator!\n\n");
    printConspiracyTheory(&theories[randomIndex]);
    
    return 0;
}