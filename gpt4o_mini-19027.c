//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_DETAILS 5
#define MAX_LENGTH 256

// Struct to hold conspiracy theory details
typedef struct {
    char* theory;
    char* details[MAX_DETAILS];
} ConspiracyTheory;

// Function to initialize conspiracy theories
void initializeTheories(ConspiracyTheory theories[]) {
    theories[0].theory = "The Moon Landing Was Staged";
    theories[0].details[0] = "The shadows in the photographs don’t align with sunlight.";
    theories[0].details[1] = "The flag waved in the air as if there was wind.";
    theories[0].details[2] = "They used a studio in Area 51.";
    theories[0].details[3] = "NASA employs actors to fool the public.";
    theories[0].details[4] = "The entire event was broadcast live from a hidden location.";

    theories[1].theory = "Birds Are Government Drones";
    theories[1].details[0] = "Birds observe human activities for the government.";
    theories[1].details[1] = "Birds were replaced by drones post-9/11.";
    theories[1].details[2] = "The high frequency sounds are signals.";
    theories[1].details[3] = "They use advanced AI to mimic real birds.";
    theories[1].details[4] = "Pigeons are the biggest threat due to their numbers.";

    theories[2].theory = "The Earth is Flat";
    theories[2].details[0] = "Flight paths are suspiciously straight.";
    theories[2].details[1] = "Horizons always appear flat, never curved.";
    theories[2].details[2] = "NASA hides the truth about the world.";
    theories[2].details[3] = "People have been brainwashed into believing the globe model.";
    theories[2].details[4] = "Antarctica is a giant ice wall keeping us in.";

    theories[3].theory = "Elvis Lives";
    theories[3].details[0] = "Sightings of Elvis in various parts of the world.";
    theories[3].details[1] = "His death was faked to escape fame.";
    theories[3].details[2] = "His last concert was a hoax.";
    theories[3].details[3] = "Graceland has secret passages.";
    theories[3].details[4] = "He communicates through coded messages in music.";

    theories[4].theory = "Aliens Control Our Government";
    theories[4].details[0] = "Documents about Area 51 are heavily redacted.";
    theories[4].details[1] = "Political figures have close encounters.";
    theories[4].details[2] = "Isolated incidents of abduction are covered up.";
    theories[4].details[3] = "Symbols in crop circles hint at advanced intelligence.";
    theories[4].details[4] = "The Illuminati is linked to extraterrestrial life.";

    theories[5].theory = "The Rapture is Near";
    theories[5].details[0] = "Signs of the apocalypse are everywhere.";
    theories[5].details[1] = "Natural disasters are warnings from above.";
    theories[5].details[2] = "Politicians are working with religious factions.";
    theories[5].details[3] = "Mass hysteria indicates people feel impending doom.";
    theories[5].details[4] = "Celestial events signify the return.";

    theories[6].theory = "Bigfoot is an Interdimensional Being";
    theories[6].details[0] = "All footage of Bigfoot is blurry and strange.";
    theories[6].details[1] = "Witnesses report strange lights during sightings.";
    theories[6].details[2] = "People who search for Bigfoot never return.";
    theories[6].details[3] = "He is a guardian of the forest’s hidden secrets.";
    theories[6].details[4] = "Bigfoot sightings coincide with high-tech experiments.";

    theories[7].theory = "COVID-19 was an Experiment";
    theories[7].details[0] = "The virus leaked from a lab in Wuhan.";
    theories[7].details[1] = "Control measures were a test for civil obedience.";
    theories[7].details[2] = "The vaccine contains tracking devices.";
    theories[7].details[3] = "Pharmaceutical companies profit from hysteria.";
    theories[7].details[4] = "Government populations are being monitored.";

    theories[8].theory = "Free Energy is Being Suppressed";
    theories[8].details[0] = "Inventors keep disappearing with their technology.";
    theories[8].details[1] = "Fossil fuel companies suppress advancements.";
    theories[8].details[2] = "Government grants hidden to keep innovation down.";
    theories[8].details[3] = "Alternative energy patents mysteriously vanish.";
    theories[8].details[4] = "People are distracted from focusing on real solutions.";

    theories[9].theory = "Time Travel is Possible but Restricted";
    theories[9].details[0] = "Government agents are from the future.";
    theories[9].details[1] = "Historical events are subtly altered.";
    theories[9].details[2] = "Secret societies control time travel technology.";
    theories[9].details[3] = "Reports of déjà vu are warnings of time glitches.";
    theories[9].details[4] = "Time travelers observe humankind and manipulate events.";
}

// Function to generate a random conspiracy theory
void generateRandomTheory(ConspiracyTheory theories[]) {
    srand(time(NULL));
    int index = rand() % MAX_THEORIES;

    printf("Conspiracy Theory:\n");
    printf("%s\n", theories[index].theory);
    printf("Details:\n");
    for (int i = 0; i < MAX_DETAILS; i++) {
        printf("- %s\n", theories[index].details[i]);
    }
}

int main() {
    ConspiracyTheory theories[MAX_THEORIES];
    initializeTheories(theories);
    
    char choice;
    
    do {
        generateRandomTheory(theories);
        printf("\nWould you like to generate another conspiracy theory? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for exploring the conspiracy world. Remember, stay curious!\n");
    return 0;
}