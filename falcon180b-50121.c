//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VIRUSES 10
#define MAX_VIRUS_NAME_LENGTH 100
#define MAX_FILE_NAME_LENGTH 1000

typedef struct {
    char name[MAX_VIRUS_NAME_LENGTH];
    char signature[MAX_FILE_NAME_LENGTH];
} virus;

virus viruses[MAX_VIRUSES] = {
    {"MyDoom", "This is the MyDoom virus"},
    {"ILOVEYOU", "I love you"},
    {"CodeRed", "Hacked By Chinese!"},
    {"Slammer", "Welcome to www.sapphire.org"},
    {"SQLSlammer", "This is the SQLSlammer virus"},
    {"Blaster", "Billy was here"},
    {"Sasser", "Why do you hate me?"},
    {"Nimda", "Concept Virus (CV) V.5"},
    {"Melissa", "Important Message From"},
    {"Badtrans", "Re: Your password"}
};

int num_viruses = sizeof(viruses) / sizeof(virus);

int search_virus(char *filename) {
    FILE *file;
    char line[MAX_FILE_NAME_LENGTH];
    int i, j;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return -1;
    }

    for (i = 0; i < num_viruses; i++) {
        for (j = 0; j < strlen(viruses[i].signature); j++) {
            if (fgets(line, MAX_FILE_NAME_LENGTH, file) == NULL) {
                fclose(file);
                return -1;
            }
            if (tolower(line[j])!= tolower(viruses[i].signature[j])) {
                fclose(file);
                return 0;
            }
        }
        printf("Virus found: %s\n", viruses[i].name);
        return 1;
    }

    fclose(file);
    return 0;
}

int main(int argc, char *argv[]) {
    int i, result;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    result = search_virus(argv[1]);

    if (result == 1) {
        printf("File is infected with a virus!\n");
    } else if (result == 0) {
        printf("File is clean.\n");
    } else {
        printf("Error scanning file.\n");
    }

    return 0;
}