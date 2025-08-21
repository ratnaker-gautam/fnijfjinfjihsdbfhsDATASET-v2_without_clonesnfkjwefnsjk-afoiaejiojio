//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLIQUES 100
#define MAX_CLIQUENAME 50
#define MAX_DOC_LENGTH 1024
#define MAX_HINT_LENGTH 256

typedef struct {
    char name[MAX_CLIQUENAME];
    char hints[MAX_CLIQUES][MAX_HINT_LENGTH];
    int hint_count;
} Clique;

typedef struct {
    Clique cliques[MAX_CLIQUES];
    int clique_count;
} EvidenceBag;

void initEvidenceBag(EvidenceBag *eb) {
    eb->clique_count = 0;
}

void addClique(EvidenceBag *eb, const char *cliqueName) {
    if(eb->clique_count < MAX_CLIQUES) {
        strcpy(eb->cliques[eb->clique_count].name, cliqueName);
        eb->cliques[eb->clique_count].hint_count = 0;
        eb->clique_count++;
    } else {
        printf("Cannot add more cliques. Capacity reached.\n");
    }
}

void addHintToClique(EvidenceBag *eb, const char *cliqueName, const char *hint) {
    for(int i = 0; i < eb->clique_count; i++) {
        if(strcmp(eb->cliques[i].name, cliqueName) == 0) {
            if(eb->cliques[i].hint_count < MAX_CLIQUES) {
                strcpy(eb->cliques[i].hints[eb->cliques[i].hint_count], hint);
                eb->cliques[i].hint_count++;
                return;
            } else {
                printf("Cannot add more hints to clique %s. Capacity reached.\n", cliqueName);
            }
        }
    }
    printf("Clique %s not found.\n", cliqueName);
}

void displayEvidenceBag(EvidenceBag *eb) {
    for(int i = 0; i < eb->clique_count; i++) {
        printf("Clique: %s\n", eb->cliques[i].name);
        for(int j = 0; j < eb->cliques[i].hint_count; j++) {
            printf("  Hint %d: %s\n", j + 1, eb->cliques[i].hints[j]);
        }
    }
}

void solveCase(EvidenceBag *eb) {
    printf("\n--- Solving Case ---\n");
    // Simple logic to solve the case based on cliques and hints
    for(int i = 0; i < eb->clique_count; i++) {
        if(eb->cliques[i].hint_count > 0) {
            printf("Investigating clique: %s\n", eb->cliques[i].name);
            printf("Hints found:\n");
            for(int j = 0; j < eb->cliques[i].hint_count; j++) {
                printf("  - %s\n", eb->cliques[i].hints[j]);
            }
        }
    }
    printf("Case Solved! A conclusion is drawn from the insights!\n");
}

int main() {
    EvidenceBag evidenceBag;
    initEvidenceBag(&evidenceBag);

    // Adding cliques and hints as if we are collecting evidence
    addClique(&evidenceBag, "The Baker Street Gang");
    addHintToClique(&evidenceBag, "The Baker Street Gang", "Found footprints near the crime scene.");
    addHintToClique(&evidenceBag, "The Baker Street Gang", "Witness heard a suspicious conversation.");

    addClique(&evidenceBag, "The Taverns at Whitechapel");
    addHintToClique(&evidenceBag, "The Taverns at Whitechapel", "Frequent visits by a hooded man.");
    addHintToClique(&evidenceBag, "The Taverns at Whitechapel", "Unusual drink orders.");

    // Display collected evidence
    displayEvidenceBag(&evidenceBag);

    // Solve the case based on clues found
    solveCase(&evidenceBag);
    
    return 0;
}