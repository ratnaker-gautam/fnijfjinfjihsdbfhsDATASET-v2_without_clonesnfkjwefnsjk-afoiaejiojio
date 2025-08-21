//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VIRUSES 10
#define MAX_VIRUS_NAME_LEN 50

typedef struct {
    char name[MAX_VIRUS_NAME_LEN];
    char signature[MAX_VIRUS_NAME_LEN];
} virus;

int num_viruses = 0;
virus viruses[MAX_VIRUSES];

void add_virus(char* name, char* signature) {
    if (num_viruses >= MAX_VIRUSES) {
        printf("Error: Too many viruses.\n");
        return;
    }

    strcpy(viruses[num_viruses].name, name);
    strcpy(viruses[num_viruses].signature, signature);

    num_viruses++;
}

int scan_file(char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        return 1;
    }

    char buffer[1024];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file))!= 0) {
        for (int i = 0; i < num_viruses; i++) {
            if (memcmp(buffer, viruses[i].signature, strlen(viruses[i].signature)) == 0) {
                printf("Virus found: %s\n", viruses[i].name);
                return 1;
            }
        }
    }

    fclose(file);
    return 0;
}

int main() {
    add_virus("MyVirus", "This is my virus");
    add_virus("YourVirus", "This is your virus");

    char filename[100];
    printf("Enter filename to scan: ");
    scanf("%s", filename);

    int result = scan_file(filename);

    if (result == 0) {
        printf("No viruses found.\n");
    }

    return 0;
}