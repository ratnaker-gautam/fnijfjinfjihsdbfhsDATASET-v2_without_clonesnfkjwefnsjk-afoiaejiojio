//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CASES 100 
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char suspect[NAME_LENGTH];
    char location[NAME_LENGTH];
    char evidence[NAME_LENGTH];
} Case;

typedef struct {
    Case cases[MAX_CASES];
    int count;
} CaseBook;

void initializeCaseBook(CaseBook *casebook) {
    casebook->count = 0;
}

void addCase(CaseBook *casebook, const char *name, const char *suspect, const char *location, const char *evidence) {
    if(casebook->count < MAX_CASES) {
        strcpy(casebook->cases[casebook->count].name, name);
        strcpy(casebook->cases[casebook->count].suspect, suspect);
        strcpy(casebook->cases[casebook->count].location, location);
        strcpy(casebook->cases[casebook->count].evidence, evidence);
        casebook->count++;
    } else {
        printf("Case book is full! Cannot add more cases.\n");
    }
}

void displayCases(const CaseBook *casebook) {
    printf("Sherlock Holmes Case Book:\n");
    for (int i = 0; i < casebook->count; i++) {
        printf("Case #%d: %s\n", i + 1, casebook->cases[i].name);
        printf("  Suspect: %s\n", casebook->cases[i].suspect);
        printf("  Location: %s\n", casebook->cases[i].location);
        printf("  Evidence: %s\n", casebook->cases[i].evidence);
        printf("\n");
    }
}

void findCasesBySuspect(const CaseBook *casebook, const char *suspect) {
    printf("Cases involving suspect: %s\n", suspect);
    int found = 0;
    for (int i = 0; i < casebook->count; i++) {
        if (strcmp(casebook->cases[i].suspect, suspect) == 0) {
            printf("Case: %s at %s with evidence: %s\n", 
                    casebook->cases[i].name, 
                    casebook->cases[i].location, 
                    casebook->cases[i].evidence);
            found = 1;
        }
    }
    if (!found) {
        printf("No cases found for suspect: %s\n", suspect);
    }
}

void findCasesByLocation(const CaseBook *casebook, const char *location) {
    printf("Cases reported in location: %s\n", location);
    int found = 0;
    for (int i = 0; i < casebook->count; i++) {
        if (strcmp(casebook->cases[i].location, location) == 0) {
            printf("Case: %s, Suspect: %s, Evidence: %s\n", 
                    casebook->cases[i].name, 
                    casebook->cases[i].suspect, 
                    casebook->cases[i].evidence);
            found = 1;
        }
    }
    if (!found) {
        printf("No cases found in location: %s\n", location);
    }
}

void saveCasesToFile(const CaseBook *casebook, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < casebook->count; i++) {
        fprintf(file, "%s,%s,%s,%s\n", 
                casebook->cases[i].name, 
                casebook->cases[i].suspect, 
                casebook->cases[i].location, 
                casebook->cases[i].evidence);
    }
    fclose(file);
    printf("Cases saved to %s successfully.\n", filename);
}

void loadCasesFromFile(CaseBook *casebook, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading.\n");
        return;
    }

    char line[200];
    while (fgets(line, sizeof(line), file) && casebook->count < MAX_CASES) {
        char *name = strtok(line, ",");
        char *suspect = strtok(NULL, ",");
        char *location = strtok(NULL, ",");
        char *evidence = strtok(NULL, ",");
        
        if (name && suspect && location && evidence) {
            addCase(casebook, name, suspect, location, evidence);
        }
    }
    fclose(file);
    printf("Cases loaded from %s successfully.\n", filename);
}

int main() {
    CaseBook casebook;
    initializeCaseBook(&casebook);
    
    addCase(&casebook, "The Hound of the Baskervilles", "Jack Stapleton", "Baskerville Hall", "Footprints");
    addCase(&casebook, "A Scandal in Bohemia", "Irene Adler", "Baker Street", "Photograph");
    addCase(&casebook, "The Adventure of the Speckled Band", "Grimsby Roylott", "Stoke Moran", "Snake");
    addCase(&casebook, "The Adventure of the Blue Carbuncle", "James Ryder", "Covent Garden", "Blue Carbuncle");
    
    displayCases(&casebook);
    
    findCasesBySuspect(&casebook, "Irene Adler");
    findCasesByLocation(&casebook, "Baker Street");
    
    const char *filename = "casebook.txt";
    saveCasesToFile(&casebook, filename);
    
    CaseBook loadedCasebook;
    initializeCaseBook(&loadedCasebook);
    loadCasesFromFile(&loadedCasebook, filename);
    displayCases(&loadedCasebook);

    return 0;
}