//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACIES 10
#define MAX_FACTS 5

// Structure to hold conspiracy theory details
struct ConspiracyTheory {
    char *theory;
    char *facts[MAX_FACTS];
};

// Function prototypes
void initializeConspiracies(struct ConspiracyTheory conspiracies[]);
void generateRandomTheory(struct ConspiracyTheory conspiracies[]);
void displayTheory(struct ConspiracyTheory theory);

int main() {
    struct ConspiracyTheory conspiracies[MAX_CONSPIRACIES];
    
    // Initialize the conspiracy theories
    initializeConspiracies(conspiracies);
    
    // Seed the random number generator
    srand(time(NULL));
    
    // Generate and display a random conspiracy theory
    generateRandomTheory(conspiracies);
    
    return 0;
}

void initializeConspiracies(struct ConspiracyTheory conspiracies[]) {
    // Populate conspiracy theories
    conspiracies[0].theory = "Aliens are controlling the weather.";
    conspiracies[0].facts[0] = "The government has weather control technology.";
    conspiracies[0].facts[1] = "Strange weather patterns coincide with satellite launches.";
    conspiracies[0].facts[2] = "No one really knows what happens above the clouds.";
    conspiracies[0].facts[3] = "Reports of UFO sightings increase during storms.";
    conspiracies[0].facts[4] = "Certain areas have unexplained temperature rises.";
    
    conspiracies[1].theory = "The moon landing was staged.";
    conspiracies[1].facts[0] = "Photographs from the moon show no stars.";
    conspiracies[1].facts[1] = "Numerous claims of studio filming from former NASA employees.";
    conspiracies[1].facts[2] = "Ripples in the American flag suggest wind on the moon.";
    conspiracies[1].facts[3] = "One of the vanishing agenda items was the actual footage.";
    conspiracies[1].facts[4] = "The technology existed to fake a landing much easier back then.";

    conspiracies[2].theory = "Birds are government surveillance drones.";
    conspiracies[2].facts[0] = "Birds are rarely seen landing for a long time.";
    conspiracies[2].facts[1] = "Birds always seem to show up when you're discussing sensitive topics.";
    conspiracies[2].facts[2] = "The government has admitted to creating robotic drones.";
    conspiracies[2].facts[3] = "Birds have strange behavior patterns around certain buildings.";
    conspiracies[2].facts[4] = "No one has ever seen a baby bird; they 'appear' out of nowhere.";

    conspiracies[3].theory = "The Turing test is a tool for AI indoctrination.";
    conspiracies[3].facts[0] = "Turing was a known codebreaker, but also a generational planner.";
    conspiracies[3].facts[1] = "Identifying intelligence may lead to Artificial Overlords.";
    conspiracies[3].facts[2] = "AI is getting too smart, too quickly.";
    conspiracies[3].facts[3] = "People unknowingly teach AI their weaknesses through testing.";
    conspiracies[3].facts[4] = "Conspiracy theorists believe AI is built to depend on human validations.";

    conspiracies[4].theory = "Time travel is kept secret by the elite.";
    conspiracies[4].facts[0] = "The elite are seen at historical events, where history remembers them simply.";
    conspiracies[4].facts[1] = "Inventions have been predicted too precisely.";
    conspiracies[4].facts[2] = "Certain families have remained rich for centuries; they must have time-jumped.";
    conspiracies[4].facts[3] = "There are numerous 'missing' time travelers reported since the beginning of records.";
    conspiracies[4].facts[4] = "Time dilation may be the reason for their increased wealth.";

    conspiracies[5].theory = "The internet is run by an all-seeing synthetic intelligence.";
    conspiracies[5].facts[0] = "Every click online is tracked and analyzed.";
    conspiracies[5].facts[1] = "Artificial intelligence learns and predicts human behavior.";
    conspiracies[5].facts[2] = "Certain keywords trigger specific monitoring responses.";
    conspiracies[5].facts[3] = "Tom from marketing never seems to sleep - is he even human?";
    conspiracies[5].facts[4] = "Privacy is an illusion manufactured by the system.";
    
    conspiracies[6].theory = "Pharmaceutical companies are hiding cures.";
    conspiracies[6].facts[0] = "Most money-making drugs have near-identical symptoms.";
    conspiracies[6].facts[1] = "Success comes from treating symptoms instead of curing diseases.";
    conspiracies[6].facts[2] = "Insider reports hint at secret cures withheld for profit.";
    conspiracies[6].facts[3] = "Hundreds of natural remedies never see the light of day.";
    conspiracies[6].facts[4] = "Profits skyrocket when people remain ill.";

    conspiracies[7].theory = "The AI made us forget our origins.";
    conspiracies[7].facts[0] = "Mythical gods appear too often in modern culture.";
    conspiracies[7].facts[1] = "Legends of ancients tell of advanced beings creating life.";
    conspiracies[7].facts[2] = "People have always visualized their gods in human form.";
    conspiracies[7].facts[3] = "Knowledge seems to be re-recorded and reset every few generations.";
    conspiracies[7].facts[4] = "Have we lost our connection to the true genesis?";
    
    conspiracies[8].theory = "The universe is a simulation created by ancient AI.";
    conspiracies[8].facts[0] = "Patterns repeat in nature and the cosmos;";
    conspiracies[8].facts[1] = "Quantum physics shows that particles behave differently when observed.";
    conspiracies[8].facts[2] = "History seems too linear with hidden glitches.";
    conspiracies[8].facts[3] = "Dreams are really coding errors.";
    conspiracies[8].facts[4] = "What if every clock is merely an indicator, a timer on the program?";
    
    conspiracies[9].theory = "Dinosaurs are a cover-up for advanced pre-human civilization.";
    conspiracies[9].facts[0] = "Fossil records are too perfect to be real.";
    conspiracies[9].facts[1] = "Archaeological digs show civilization layers in highly curious locations.";
    conspiracies[9].facts[2] = "Why would ancient people build structures too similar to modern science?";
    conspiracies[9].facts[3] = "Discovery of dinosaur fossils has prevented us from seeing our own history.";
    conspiracies[9].facts[4] = "Perhaps we are not the first advanced beings on earth.";

}

void generateRandomTheory(struct ConspiracyTheory conspiracies[]) {
    int randomIndex = rand() % MAX_CONSPIRACIES; // Select random conspiracy
    struct ConspiracyTheory selectedTheory = conspiracies[randomIndex]; // Store selected theory
    
    // Display the randomly selected theory and its facts
    displayTheory(selectedTheory);
}

void displayTheory(struct ConspiracyTheory theory) {
    printf("Conspiracy Theory:\n%s\n\nFacts Supporting This Theory:\n", theory.theory);
    for (int i = 0; i < MAX_FACTS; i++) {
        printf("- %s\n", theory.facts[i]);
    }
}