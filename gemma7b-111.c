//Gemma-7B DATASET v1.0 Category: Antivirus scanner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BYTES 1024

typedef struct Virus {
    char name[256];
    char signature[MAX_BYTES];
    int severity;
} Virus;

Virus viruses[] = {
    {"Worms", "A worm's signature", 3},
    {"Trojan Horse", "A Trojan horse's signature", 2},
    {"Backdoor", "A backdoor's signature", 1}
};

int scan_system(Virus *viruses) {
    char buffer[MAX_BYTES];
    FILE *file;
    int i, j, k, found = 0;

    for (i = 0; i < MAX_BYTES; i++) {
        buffer[i] = '\0';
    }

    file = fopen("system.txt", "r");
    if (file) {
        while (fgets(buffer, MAX_BYTES, file) != NULL) {
            for (j = 0; viruses[j].name[0] != '\0'; j++) {
                for (k = 0; viruses[j].signature[k] != '\0'; k++) {
                    if (strstr(buffer, viruses[j].signature) != NULL) {
                        found = 1;
                        printf("Virus found: %s\n", viruses[j].name);
                        break;
                    }
                }
            }
        }
        fclose(file);
    }

    return found;
}

int main() {
    int found = scan_system(viruses);

    if (found) {
        printf("System infected!\n");
    } else {
        printf("System clean.\n");
    }

    return 0;
}