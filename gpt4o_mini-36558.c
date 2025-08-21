//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME_LENGTH 256
#define MAX_VIRUS_NAME_LENGTH 50
#define MAX_VIRUS_LIST 10

typedef struct {
    char name[MAX_VIRUS_NAME_LENGTH];
    int severity;
    char incantation[MAX_VIRUS_NAME_LENGTH]; // Spell to banish the virus
} Virus;

typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    int isInfected;
} File;

void conjureVirus(Virus *virus, const char *name, int severity, const char *incantation) {
    strncpy(virus->name, name, MAX_VIRUS_NAME_LENGTH);
    virus->severity = severity;
    strncpy(virus->incantation, incantation, MAX_VIRUS_NAME_LENGTH);
}

void scanFile(File *file, Virus *viruses, int virusCount) {
    for (int i = 0; i < virusCount; i++) {
        if (strstr(file->filename, viruses[i].name) != NULL) {
            file->isInfected = 1;
            printf("Alas! The file '%s' is bewitched by the virus '%s'!\n", file->filename, viruses[i].name);
            printf("Incantation to banish: %s\n", viruses[i].incantation);
            return;
        }
    }
    file->isInfected = 0;
    printf("The file '%s' is pure, free of evil spirits.\n", file->filename);
}

int main() {
    Virus viruses[MAX_VIRUS_LIST];
    File files[MAX_VIRUS_LIST];
    int virusCount = 0;

    // Conjure the vile viruses
    conjureVirus(&viruses[virusCount++], "VampiricByte", 5, "Expelliarmus!");
    conjureVirus(&viruses[virusCount++], "MalwareDragon", 8, "Aguamenti!");
    conjureVirus(&viruses[virusCount++], "RogueSpell", 7, "Finite Incantatem!");

    // Prepare files for scanning
    strncpy(files[0].filename, "important_document.txt", MAX_FILENAME_LENGTH);
    strncpy(files[1].filename, "VampiricByte_infected.txt", MAX_FILENAME_LENGTH);
    strncpy(files[2].filename, "MalwareDragon_vault.txt", MAX_FILENAME_LENGTH);

    // Scan each file for vile viruses
    for (int i = 0; i < 3; i++) {
        printf("\nScanning file: %s\n", files[i].filename);
        scanFile(&files[i], viruses, virusCount);
        if (files[i].isInfected) {
            printf("Take caution and perform the banishment immediately!\n");
        } else {
            printf("Proceed with your quest; this file is safe!\n");
        }
    }

    printf("\nThe great quest of virus scanning is complete.\n");
    printf("Ensure to guard your files against the dark arts henceforth!\n");

    return 0;
}