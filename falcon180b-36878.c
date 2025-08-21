//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VIRUS_SIGNATURES 5

typedef struct {
    char *name;
    char *signature;
} virus_t;

virus_t viruses[VIRUS_SIGNATURES] = {
    {"Trojan.Win32.Generic", "5F4DCC4D41494456"},
    {"Worm.Win32.Sasser", "4D5A90000300000004000000"},
    {"Backdoor.Win32.DarkKomet", "323031353437303235363432"},
    {"Trojan.Win32.Agent", "4D5A90000300000000000000"},
    {"Adware.Win32.WhenU", "3F2504E000000000000000000"}
};

int scan_file(FILE *file, virus_t *viruses) {
    char buffer[4096];
    size_t bytes_read;
    int found_virus = 0;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (int i = 0; i < VIRUS_SIGNATURES; i++) {
            if (memmem(buffer, bytes_read, viruses[i].signature, strlen(viruses[i].signature))!= NULL) {
                printf("Found virus: %s\n", viruses[i].name);
                found_virus = 1;
                break;
            }
        }
    }

    return found_virus;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    int found_virus = scan_file(file, viruses);

    fclose(file);

    if (!found_virus) {
        printf("No viruses found in %s\n", argv[1]);
    }

    return 0;
}