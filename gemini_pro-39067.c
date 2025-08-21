//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: Sherlock Holmes
// A curious case of log analysis in the realm of Baker Street

#include <stdio.h>
#include <string.h>

// Our esteemed detective and his trusty sidekick
typedef struct {
    char *name;
    char *weapon;
    int suspects;
} Detective;

// A register of suspects under scrutiny
typedef struct {
    char *name;
    int sightings;
} Suspect;

// The enigmatic log, a treasure trove of clues
char *log = "Watson: Found footprints near the window.\n"
            "Mrs. Hudson: Heard a strange noise upstairs.\n"
            "Lestrade: Received an anonymous letter implicating Moriarty.\n"
            "Sherlock: Conversed with Moriarty at the Diogenes Club.\n";

// Function to initialize our esteemed detective
Detective *init_detective(char *name, char *weapon, int suspects) {
    Detective *detective = malloc(sizeof(Detective));
    detective->name = strdup(name);
    detective->weapon = strdup(weapon);
    detective->suspects = suspects;
    return detective;
}

// Function to initialize a suspect under investigation
Suspect *init_suspect(char *name, int sightings) {
    Suspect *suspect = malloc(sizeof(Suspect));
    suspect->name = strdup(name);
    suspect->sightings = sightings;
    return suspect;
}

// Watson's keen observation: footprints near the window
void analyze_footprints(Detective *detective) {
    printf("[Sherlock]: My dear Watson, the footprints near the window suggest a clandestine entry.\n");
    detective->suspects++;
}

// Mrs. Hudson's report: strange noises upstairs
void analyze_noises(Detective *detective) {
    printf("[Sherlock]: Mrs. Hudson's strange noises upstairs indicate a disturbance.\n");
    detective->suspects++;
}

// Lestrade's enigmatic letter: Moriarty's involvement
void analyze_letter(Detective *detective) {
    printf("[Sherlock]: Lestrade's letter implicates our nemesis, Moriarty. The plot thickens.\n");
    detective->suspects += 2;
}

// Sherlock's encounter: a face-to-face with Moriarty
void analyze_encounter(Detective *detective) {
    printf("[Sherlock]: My encounter with Moriarty at the Diogenes Club confirms his manipulative nature.\n");
    detective->suspects += 3;
}

// The grand finale: unmasking the culprit
void unmask_culprit(Detective *detective, Suspect *suspects[]) {
    int max_sightings = 0;
    Suspect *culprit = NULL;

    // Examine each suspect's sightings
    for (int i = 0; i < detective->suspects; i++) {
        if (suspects[i]->sightings > max_sightings) {
            max_sightings = suspects[i]->sightings;
            culprit = suspects[i];
        }
    }

    // The moment of revelation
    printf("[Sherlock]: Elementary, my dear Watson. The culprit is %s!\n", culprit->name);
}

int main() {
    // Our esteemed consulting detective and his trusty ally
    Detective *sherlock = init_detective("Sherlock Holmes", "Deduction", 0);
    Detective *watson = init_detective("John Watson", "Loyalty", 0);

    // A colorful cast of suspects
    Suspect *suspects[] = {
        init_suspect("Mycroft Holmes", 2),
        init_suspect("Irene Adler", 1),
        init_suspect("Professor Moriarty", 3),
    };

    // Analyzing the enigmatic log, one clue at a time
    analyze_footprints(sherlock);
    analyze_noises(sherlock);
    analyze_letter(sherlock);
    analyze_encounter(sherlock);

    // Unmasking the mastermind behind the cryptic log
    unmask_culprit(sherlock, suspects);

    return 0;
}