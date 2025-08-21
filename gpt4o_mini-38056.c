//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_CASES 10

typedef struct {
    int caseNumber;
    char description[256];
    int suspects;
    double evidence;
    double totalSolvingTime; // in hours
} Case;

void displayCaseDetails(Case c) {
    printf("Case #%d: %s\n", c.caseNumber, c.description);
    printf("Suspects: %d\n", c.suspects);
    printf("Evidence Score: %.2f\n", c.evidence);
    printf("Total Solving Time: %.2f hours\n\n", c.totalSolvingTime);
}

void calculateAverageEvidence(Case cases[], int count) {
    double totalEvidence = 0.0;
    for (int i = 0; i < count; i++) {
        totalEvidence += cases[i].evidence;
    }
    double averageEvidence = totalEvidence / count;
    
    printf("Average Evidence Score across %d cases: %.2f\n\n", count, averageEvidence);
}

bool isSuspicious(Case c) {
    return (c.suspects > 3 || c.evidence > 80.0);
}

void reportSuspiciousCases(Case cases[], int count) {
    printf("Suspicious Cases Report:\n");
    for (int i = 0; i < count; i++) {
        if (isSuspicious(cases[i])) {
            printf("   - Case #%d: %s (Suspects: %d, Evidence: %.2f)\n", 
                   cases[i].caseNumber, cases[i].description, 
                   cases[i].suspects, cases[i].evidence);
        }
    }
    printf("\n");
}

int main() {
    Case cases[MAX_CASES] = {
        {1, "The Mysterious Affair at Styles", 2, 75.5, 2.5},
        {2, "The Sign of the Four", 5, 85.0, 3.0},
        {3, "A Scandal in Bohemia", 1, 60.0, 1.5},
        {4, "The Adventure of the Speckled Band", 3, 90.0, 4.0},
        {5, "The Red-Headed League", 4, 70.0, 3.5},
        {6, "The Hound of the Baskervilles", 6, 95.5, 5.0},
        {7, "The Adventure of the Blue Carbuncle", 1, 50.5, 2.0},
        {8, "The Adventure of the Prior's Parks", 4, 78.0, 2.5},
        {9, "The Adventure of the Dancing Men", 2, 88.0, 3.4},
        {10, "The Adventure of the Six Napoleons", 3, 65.0, 1.0}
    };

    int numCases = 10;

    printf("Sherlock Holmes Case File Report:\n");
    for (int i = 0; i < numCases; i++) {
        displayCaseDetails(cases[i]);
    }

    calculateAverageEvidence(cases, numCases);
    reportSuspiciousCases(cases, numCases);
    
    printf("All cases have been reported. The detective's mind is now engaged in deciphering...\n");
    
    // Calculation of potential solving hours
    double totalHoursSpent = 0.0;
    for (int i = 0; i < numCases; i++) {
        totalHoursSpent += cases[i].totalSolvingTime;
    }
    
    printf("Total hours spent solving cases: %.2f hours\n", totalHoursSpent);
    
    // Calculate hours per case on average
    double averageSolvingTime = totalHoursSpent / numCases;
    printf("Average Solving Time per Case: %.2f hours\n", averageSolvingTime);
    
    printf("Conclusively, the minds of detectives like myself need to stay sharp through calculations!\n");
    return 0;
}