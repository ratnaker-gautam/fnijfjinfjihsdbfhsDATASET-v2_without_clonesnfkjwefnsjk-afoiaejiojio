//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUS_SIGNATURES 10
#define BUFFER_SIZE 512
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char signature[BUFFER_SIZE];
} Virus;

typedef struct {
    Virus viruses[MAX_VIRUS_SIGNATURES];
    int count;
} Antivirus;

void initializeAntivirus(Antivirus *antivirus) {
    strcpy(antivirus->viruses[0].name, "Dreadful Pestilence");
    strcpy(antivirus->viruses[0].signature, "DR34D-3D-P3ST1L3NC3");
    
    strcpy(antivirus->viruses[1].name, "Menacing Plague");
    strcpy(antivirus->viruses[1].signature, "M3N4C1NG-PLAGUE");
    
    strcpy(antivirus->viruses[2].name, "Wretched Sickness");
    strcpy(antivirus->viruses[2].signature, "WRETCHE3D-S1CKN3SS");

    antivirus->count = 3; // Count of known viruses
}

void searchForViruses(FILE *file, Antivirus *antivirus) {
    char buffer[BUFFER_SIZE];
    int line_number = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        line_number++;
        
        for (int i = 0; i < antivirus->count; i++) {
            if (strstr(buffer, antivirus->viruses[i].signature)) {
                printf("Alas! The file doth harbor the foul virus '%s' at line %d!\n", 
                        antivirus->viruses[i].name, line_number);
            }
        }
    }
}

void scanFile(const char *filename, Antivirus *antivirus) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Oh no! I cannot open the mystical tome: %s\n", filename);
        return;
    }

    printf("Scanning the ancient scroll: %s\n", filename);
    searchForViruses(file, antivirus);
    fclose(file);
}

void displayInstructions() {
    printf("Hark! The command to invoke the antivirus is as follows:\n");
    printf("Usage: ./medieval_virus_scanner <filename>\n");
    printf("Where <filename> be the name of the scroll thou wish to scan.\n");
}

int main(int argc, char *argv[]) {
    Antivirus antivirus;
    initializeAntivirus(&antivirus);

    if (argc != 2) {
        displayInstructions();
        return EXIT_FAILURE;
    }

    scanFile(argv[1], &antivirus);
    
    printf("The scanning hath concluded. Remain vigilant, brave user!\n");
    return EXIT_SUCCESS;
}