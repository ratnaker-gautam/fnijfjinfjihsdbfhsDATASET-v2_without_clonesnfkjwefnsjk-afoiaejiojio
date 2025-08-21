//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACIES 10
#define MAX_FACTS 20
#define MAX_THEORIES 5

// Various categories for the conspiracy theory generator
const char *conspiracy_categories[MAX_CONSPIRACIES] = {
    "aliens", "government", "big pharma", 
    "media manipulation", "climate change", 
    "mind control", "secret societies", 
    "banking elites", "surveillance", 
    "food industry"
};

// Sets of facts associated with categories
const char *facts[MAX_CONSPIRACIES][MAX_FACTS] = {
    {"Area 51 is real.", "The moon landing was staged.", "Aliens are among us.", "UFOs are government drones.", "We are controlled by reptilian aliens.", 
     "The Roswell incident is a cover-up.", "Ancient aliens built the pyramids.", "Crop circles are messages from aliens.", "Time travel is possible with alien technology.", "The government hides the truth about extraterrestrials."},

    {"All politicians are puppets.", "The CIA controls everything from behind the scenes.", "9/11 was an inside job.", "The media is the propaganda arm of the state.", 
     "Assassinations are staged events.", "Vaccines are tools for population control.", "History is written by the victors.", "Politicians are selected, not elected.", 
     "The NSA is watching you.", "The surveillance state is upon us."},

    {"Pharmaceutical companies profit from illness.", "The government suppresses natural medicine.", "Cures for diseases are being withheld.", 
     "Big Pharma runs the FDA.", "All natural supplements are villainized.", "The opioid crisis was engineered.", "Cancer is a profitable industry.", 
     "Doctors are trained to perpetuate illness.", "The health industry is a scam.", "Health insurance companies control medical care."},

    {"The news is scripted.", "Social media is used to manipulate opinions.", "False flag operations are routine.", "The power of suggestion influences reality.", 
     "Reports are biased based on funding sources.", "TV programming shapes our perception of reality.", "The 'Crisis Actor' phenomenon is real.", 
     "Holograms are used in major events.", "Reality TV is a form of social monitoring.", "The concept of free press is a myth."},

    {"Climate change is a scam.", "Weather modification is a reality.", "The Global Warming alarmists are funded by oil companies.", 
     "Natural disasters are manipulated for profit.", "There's technology to reverse global warming they won't share.", 
     "Earth is flat, and we're told otherwise.", "Solar events influence climate more than human activity.", 
     "The carbon tax is a money-making scheme.", "Geoengineering will destroy our planet.", "Green energy is a tool for control."}
};

// Unique conspiracy theory format
const char *theories[MAX_THEORIES] = {
    "What if the %s are actually working with %s to control us?",
    "Could it be true that %s has ties with %s to cover up the real issue?",
    "Is it possible that %s are all part of a plan orchestrated by %s?",
    "Imagine if %s is just a distraction from what %s is really doing?",
    "What if %s and %s are collaborating to alter human perception?"
};

// Function to get a random element from an array
const char* get_random_element(const char *array[], int size) {
    return array[rand() % size];
}

// Function to generate a conspiracy theory
void generate_conspiracy_theory() {
    // Seed random number generator
    srand(time(NULL));

    // Randomly select a category and a corresponding fact
    int category_index = rand() % MAX_CONSPIRACIES;
    const char* category = conspiracy_categories[category_index];
    const char* fact = get_random_element(facts[category_index], MAX_FACTS);

    // Randomly select another category for the theory
    int theory_target_index;
    do {
        theory_target_index = rand() % MAX_CONSPIRACIES;
    } while (theory_target_index == category_index); // Prevent selecting the same category

    // Create and display the conspiracy theory
    const char *theory_format = get_random_element(theories, MAX_THEORIES);
    printf(theory_format, category, conspiracy_categories[theory_target_index]);
    printf("\nFact: %s\n\n", fact);
}

int main() {
    printf("Welcome to the C Random Conspiracy Theory Generator!\n");
    printf("Generating unique conspiracy theories...\n\n");

    // Generate a number of conspiracy theories
    for (int i = 0; i < 5; i++) {
        generate_conspiracy_theory();
    }

    return 0;
}