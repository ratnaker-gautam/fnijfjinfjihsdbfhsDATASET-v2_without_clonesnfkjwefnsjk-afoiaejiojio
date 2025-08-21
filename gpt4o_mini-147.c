//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 100
#define MAX_SIZE 256

// Structure to hold a conspiracy theory
typedef struct {
    char theory[MAX_SIZE];
} ConspiracyTheory;

// Function to initialize the theory list
void initialize_theories(ConspiracyTheory theories[]) {
    const char* samples[] = {
        "The moon landing was staged by cats",
        "Aliens run a coffee shop on Mars",
        "The government is using pigeons to spy on citizens",
        "Dinosaurs are living amongst us disguised as celebrities",
        "Time travel is real, and they’re using it to sell us retro products",
        "The internet is actually a conspiracy created by lizards",
        "Every celebrity has a doppelganger to distract from their true nature",
        "Health food is a plot by fast food companies to sell more fries",
        "The Bermuda Triangle is actually a portal to another dimension",
        "Bigfoot is a secret government agent protecting the forests",
        "The world is flat, and the edges are guarded by a secret society",
        "5G towers are emitting mind-controlling frequencies",
        "Every historical photograph has been digitally altered for control",
        "Mermaids exist, and they control the tides for their own gain",
        "Reptilians manipulate human emotions through pop music",
        "The sun is actually a hologram to blind us from the truth",
        "Your fridge is watching you and reporting back to your toaster",
        "All the great inventors were actually time travelers",
        "Chocolate was invented by aliens who enjoy human reactions",
        "Ocean waves are caused by mermaids' laughter",
        "The real reason for global warming is a secret mining operation in Antarctica",
        "Wormholes exist, and they’re in your backyard disguised as trees",
        "Your dog is a secret agent for an underground society",
        "Plants can communicate and are plotting against humanity",
        "The world government is run by sentient AIs pretending to be humans",
        "All historical wars were scripted by a Hollywood movie studio",
        "The calendar year is altered every century by time travelers",
        "Birds are just government drones monitoring your every move",
        "Vaccines were developed to keep humans from realizing their true potential",
        "The entire internet is a simulation to distract us from the truth",
        "The Great Wall of China was built to keep out aliens, not invaders",
        "Every time it rains, it’s actually a signal from the global cabal",
        "Your dreams are a way for extraterrestrials to communicate",
        "The Titanic was sunk by the government to hide its cargo of treasures",
        "The Loch Ness Monster is actually a prehistoric government bio-engineering project",
        "Cows are actually sentient beings plotting against humans",
        "Every fruit is genetically modified to test human reactions",
        "Your neighbors are time travelers here to observe life in the past",
        "The remote control is actually a device that stores our thoughts",
        "Aliens are using social media to study human relationships",
        "Famous artworks contain hidden messages about our future",
        "Your pet goldfish holds the key to time travel",
        "The Great Sphinx is protecting an ancient secret technology",
    };

    int sample_count = sizeof(samples) / sizeof(samples[0]);
    
    for (int i = 0; i < sample_count; i++) {
        strncpy(theories[i].theory, samples[i], MAX_SIZE);
    }
}

// Function to generate a random conspiracy theory
void generate_random_theory(ConspiracyTheory theories[], int theory_count) {
    srand(time(NULL)); // Seed the random number generator
    int index = rand() % theory_count; // Get a random index
    printf("Conspiracy Theory: %s\n", theories[index].theory);
}

// Main function
int main() {
    ConspiracyTheory theories[MAX_THEORIES];
    initialize_theories(theories);

    char choice;

    do {
        printf("Welcome to the Random Conspiracy Theory Generator!\n");
        printf("Press 'g' to generate a conspiracy theory, or 'q' to quit: ");
        choice = getchar();
        getchar(); // Consume newline character

        if(choice == 'g') {
            generate_random_theory(theories, MAX_THEORIES);
        } else if(choice != 'q') {
            printf("Invalid choice!\n");
        }

    } while (choice != 'q');

    printf("Thank you for using the Random Conspiracy Theory Generator! Goodbye!\n");
    return 0;
}