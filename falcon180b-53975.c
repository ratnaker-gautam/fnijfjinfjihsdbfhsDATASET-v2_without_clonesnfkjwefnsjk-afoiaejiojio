//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUSES 100
#define VIRUS_NAME_LENGTH 50

typedef struct {
    char name[VIRUS_NAME_LENGTH];
    char signature[100];
} Virus;

Virus viruses[MAX_VIRUSES];
int num_viruses;

void add_virus(char* name, char* signature) {
    if (num_viruses >= MAX_VIRUSES) {
        printf("Error: Maximum number of viruses reached.\n");
        return;
    }

    strcpy(viruses[num_viruses].name, name);
    strcpy(viruses[num_viruses].signature, signature);

    num_viruses++;
}

int scan_file(char* filename) {
    FILE* file;
    char buffer[1000];
    int file_size;
    int i;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return -1;
    }

    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    while (fread(buffer, 1, 1000, file) > 0) {
        for (i = 0; i < num_viruses; i++) {
            if (strstr(buffer, viruses[i].signature)!= NULL) {
                printf("Virus found: %s\n", viruses[i].name);
                return 1;
            }
        }
    }

    fclose(file);
    return 0;
}

int main() {
    add_virus("MyDoom", "This is the MyDoom virus");
    add_virus("ILOVEYOU", "I LOVE YOU!");

    char filename[100];
    printf("Enter a filename to scan: ");
    scanf("%s", filename);

    int result = scan_file(filename);

    if (result == 0) {
        printf("No viruses found.\n");
    }

    return 0;
}