//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_VIRUSES 100
#define MAX_VIRUS_LENGTH 100

// virus signatures
char *viruses[MAX_VIRUSES] = {
    "Klez",
    "Mydoom",
    "Sobig",
    "ILoveYou",
    "Blaster",
    "Sasser",
    "CodeRed",
    "Melissa",
    "Conficker",
    "Stuxnet",
    "WannaCry",
    // add more viruses here...
};

int num_viruses = 0;

void add_virus(char *virus) {
    if (num_viruses >= MAX_VIRUSES) {
        printf("Error: too many viruses!\n");
        return;
    }
    viruses[num_viruses] = strdup(virus);
    num_viruses++;
}

int scan_file(char *filename) {
    FILE *file;
    char buffer[MAX_VIRUS_LENGTH];
    int virus_found = 0;
    int i;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        return -1;
    }

    while (fread(buffer, 1, MAX_VIRUS_LENGTH, file) > 0) {
        for (i = 0; i < num_viruses; i++) {
            if (strstr(buffer, viruses[i])!= NULL) {
                printf("Virus found: %s\n", viruses[i]);
                virus_found = 1;
                break;
            }
        }
        if (virus_found) break;
    }

    fclose(file);
    return virus_found;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    int virus_found = scan_file(filename);

    if (virus_found) {
        printf("File is infected with a virus!\n");
        return 1;
    } else {
        printf("File is clean.\n");
        return 0;
    }
}