//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define VIRUS_SIGNATURES 4

typedef struct {
    char *name;
    char *signature;
} virus_t;

virus_t viruses[] = {
    {"W32.Stuxnet", "rootkit.stuxnet.a"},
    {"W32.Sality", "PE_Sality.AT"},
    {"W32.Zbot", "Trojan.Zbot"},
    {"W32.Kelihos", "Worm.Kelihos"}
};

int scan_file(char *filename) {
    FILE *fp;
    char buffer[4096];
    int i, j, found = 0;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        return -1;
    }

    while (fread(buffer, 1, sizeof(buffer), fp) > 0) {
        for (i = 0; i < VIRUS_SIGNATURES; i++) {
            for (j = 0; j < strlen(viruses[i].signature); j++) {
                if (tolower(buffer[j])!= tolower(viruses[i].signature[j])) {
                    break;
                }
                if (j == strlen(viruses[i].signature) - 1) {
                    printf("Virus found: %s\n", viruses[i].name);
                    found = 1;
                    break;
                }
            }
        }
        if (found) {
            break;
        }
    }

    fclose(fp);
    return found;
}

int main(int argc, char *argv[]) {
    int i, found = 0;

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return -1;
    }

    for (i = 0; i < VIRUS_SIGNATURES; i++) {
        printf("Scanning for %s...\n", viruses[i].name);
        found += scan_file(argv[1])? 1 : 0;
    }

    if (!found) {
        printf("No viruses found.\n");
    }

    return 0;
}