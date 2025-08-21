//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUSES 10
#define MAX_FILE_NAME_LENGTH 100
#define MAX_VIRUS_NAME_LENGTH 50

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char virus_name[MAX_VIRUS_NAME_LENGTH];
} Virus;

int num_viruses = 0;
Virus viruses[MAX_VIRUSES];

void add_virus(char* file_name, char* virus_name) {
    if (num_viruses >= MAX_VIRUSES) {
        printf("Error: Too many viruses!\n");
        return;
    }

    strcpy(viruses[num_viruses].file_name, file_name);
    strcpy(viruses[num_viruses].virus_name, virus_name);

    num_viruses++;
}

int scan_file(char* file_name) {
    FILE* fp;
    char line[100];
    int found_virus = 0;

    fp = fopen(file_name, "r");

    if (fp == NULL) {
        printf("Error: Could not open file %s\n", file_name);
        return -1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        int i;

        for (i = 0; i < num_viruses; i++) {
            if (strstr(line, viruses[i].virus_name)!= NULL) {
                printf("Virus found in file %s: %s\n", file_name, viruses[i].virus_name);
                found_virus = 1;
                break;
            }
        }

        if (found_virus) break;
    }

    fclose(fp);

    return found_virus;
}

int main() {
    add_virus("example.txt", "Hello World");
    add_virus("example2.txt", "Goodbye World");

    scan_file("example.txt");
    scan_file("example2.txt");

    return 0;
}