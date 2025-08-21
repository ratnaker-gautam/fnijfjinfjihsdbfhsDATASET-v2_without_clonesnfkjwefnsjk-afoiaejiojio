//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

// Define a structure for clues
struct Clue {
    char description[100];
    int importance; // 1 to 10
};

// Define a structure for suspects
struct Suspect {
    char name[50];
    char alibi[100];
    int suspiciousScore; // 1 to 10
};

// Function prototypes
void displayClues(struct Clue clues[], int size);
void displaySuspects(struct Suspect suspects[], int size);
void findMostSuspiciousSuspect(struct Suspect suspects[], int size);
void analyzeClues(struct Clue clues[], int size);

int main() {
    printf("Welcome to Sherlock Holmes: The Mystery of the Missing Diamond.\n");
    
    struct Clue clues[5] = {
        {"Footprints near the window", 7},
        {"A torn piece of cloth", 6},
        {"A broken lock on the door", 5},
        {"A mysterious letter", 8},
        {"Strange noises reported by neighbors", 4}
    };
    
    struct Suspect suspects[3] = {
        {"John Watson", "I was at the library studying.", 2},
        {"Mary Sutherland", "I was attending a tea party.", 7},
        {"Professor Moriarty", "I have an alibi, I was abroad.", 9}
    };
    
    printf("\n** Clues Gathered **\n");
    displayClues(clues, 5);
    
    printf("\n** Suspects Identified **\n");
    displaySuspects(suspects, 3);
    
    printf("\n** Analyzing the Clues **\n");
    analyzeClues(clues, 5);

    printf("\n** Finding the Most Suspicious Suspect... **\n");
    findMostSuspiciousSuspect(suspects, 3);

    printf("\nThe case is now solved! Thank you for your assistance, Watson.\n");

    return 0;
}

void displayClues(struct Clue clues[], int size) {
    for (int i = 0; i < size; i++) {
        printf("Clue %d: %s (Importance: %d)\n", i + 1, clues[i].description, clues[i].importance);
    }
}

void displaySuspects(struct Suspect suspects[], int size) {
    for (int i = 0; i < size; i++) {
        printf("Suspect %d: %s (Alibi: %s, Suspicious Score: %d)\n", 
                i + 1, suspects[i].name, suspects[i].alibi, suspects[i].suspiciousScore);
    }
}

void findMostSuspiciousSuspect(struct Suspect suspects[], int size) {
    int maxScore = 0;
    struct Suspect mostSuspicious;

    for (int i = 0; i < size; i++) {
        if (suspects[i].suspiciousScore > maxScore) {
            maxScore = suspects[i].suspiciousScore;
            mostSuspicious = suspects[i];
        }
    }

    printf("The most suspicious suspect is %s with a suspicious score of %d.\n", 
            mostSuspicious.name, mostSuspicious.suspiciousScore);
}

void analyzeClues(struct Clue clues[], int size) {
    for (int i = 0; i < size; i++) {
        if (clues[i].importance >= 6) {
            printf("Important clue detected: %s. Must investigate further!\n", clues[i].description);
        } else {
            printf("This clue seems less important: %s. Might not lead to a breakthrough.\n", clues[i].description);
        }
    }
}