//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VIRUS_LENGTH 100

typedef struct {
    char virus_name[MAX_VIRUS_LENGTH];
    char virus_signature[MAX_VIRUS_LENGTH];
} Virus;

int virus_count = 0;
Virus viruses[10];

void add_virus(char* name, char* signature) {
    if (virus_count >= 10) {
        printf("Error: Maximum virus count reached.\n");
        return;
    }

    strcpy(viruses[virus_count].virus_name, name);
    strcpy(viruses[virus_count].virus_signature, signature);

    virus_count++;
}

void scan_file(char* file_name) {
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        return;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int line_length = strlen(line);
        for (int i = 0; i < virus_count; i++) {
            if (strstr(line, viruses[i].virus_signature)!= NULL) {
                printf("Virus found: %s\n", viruses[i].virus_name);
                return;
            }
        }
    }

    printf("No viruses found.\n");
}

int main() {
    add_virus("Test Virus", "This is a test virus.");
    add_virus("Another Virus", "This is another test virus.");

    char file_name[1024];
    printf("Enter file name to scan: ");
    scanf("%s", file_name);

    scan_file(file_name);

    return 0;
}