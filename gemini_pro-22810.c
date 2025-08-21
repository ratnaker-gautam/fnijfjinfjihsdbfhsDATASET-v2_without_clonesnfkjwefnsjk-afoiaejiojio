//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Declare the arrays of conspiracy theories
char *government[10] = {"Illuminati", "Bilderberg Group", "Trilateral Commission", "Council on Foreign Relations", "Bohemian Grove", "Skull and Bones", "Bilderbergers", "CFR", "Skull & Bones", "Trilateralists"};
char *secret_societies[10] = {"Freemasons", "Rosicrucians", "Knights Templar", "Opus Dei", "Shriners", "Elks", "Moose", "Rotary", "Kiwanis", "Lions Club"};
char *extraterrestrials[10] = {"Greys", "Reptilians", "Pleiadians", "Arcturians", "Lyrians", "Sirians", "Andromedans", "Orions", "Tau Cetians", "Zetas"};
char *paranormal[10] = {"Bigfoot", "Loch Ness Monster", "Chupacabra", "Mothman", "Jersey Devil", "Wendigo", "Skinwalker", "Thunderbird", "Roc", "Kraken"};
char *other[10] = {"Flat Earth", "9/11 Trutherism", "Holocaust Denial", "Moon Landing Hoax", "Climate Change Hoax", "Chemtrails", "HAARP", "Agenda 21", "New World Order", "Illuminati"};

// Print the conspiracy theory
void print_conspiracy(char *type, char *name) {
    printf("BREAKING NEWS: %s is %s!\n", name, type);
}

// Generate a random conspiracy theory
char *generate_conspiracy() {
    // Seed the random number generator
    srand(time(NULL));

    // Choose a random type of conspiracy theory
    int type = rand() % 5;

    // Choose a random name for the conspiracy theory
    int name = rand() % 10;

    // Return the conspiracy theory
    switch (type) {
        case 0:
            return government[name];
        case 1:
            return secret_societies[name];
        case 2:
            return extraterrestrials[name];
        case 3:
            return paranormal[name];
        case 4:
            return other[name];
    }
}

// Main function
int main() {
    // Generate a random conspiracy theory
    char *conspiracy = generate_conspiracy();

    // Print the conspiracy theory
    print_conspiracy("real", conspiracy);

    return 0;
}