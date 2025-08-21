//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000

typedef struct {
    char *name;
    char *signature;
} virus_t;

virus_t viruses[] = {
    {"Worm.Mytob", "This is the Mytob worm"},
    {"Trojan.NtRootKit", "This is the NtRootKit Trojan"},
    {"Virus.Win32.Sality", "This is the Sality virus"}
};

int num_viruses = sizeof(viruses) / sizeof(virus_t);

int scan_file(FILE *file, virus_t *virus) {
    char buffer[1024];
    int found = 0;

    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
        int i;
        for (i = 0; i < num_viruses; i++) {
            if (strstr(buffer, viruses[i].signature)) {
                printf("Virus found: %s\n", viruses[i].name);
                found = 1;
                break;
            }
        }
    }

    return found;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    int found = 0;
    while (!feof(file)) {
        virus_t *virus = viruses;
        while (virus < viruses + num_viruses) {
            if (scan_file(file, virus)) {
                found = 1;
                break;
            }
            virus++;
        }

        if (found) {
            break;
        }
    }

    fclose(file);
    return 0;
}