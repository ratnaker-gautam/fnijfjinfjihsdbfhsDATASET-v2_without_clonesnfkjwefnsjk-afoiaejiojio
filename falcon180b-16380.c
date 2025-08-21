//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size to scan
#define INFECTION_MESSAGE "Infection detected!"
#define CLEAN_MESSAGE "File is clean."

typedef struct {
    char *name;
    char *signature;
    int length;
} Virus;

Virus viruses[] = {
    {"MyDoom", "abcdefghijklmnopqrstuvwxyz", 26},
    {"Sasser", "qwertyuiopasdfghjklzxcvbnm", 26},
    {"Stuxnet", "qwertyuiopasdfghjklzxcvbnm", 26},
    {"WannaCry", "qwertyuiopasdfghjklzxcvbnm", 26},
};

int num_viruses = sizeof(viruses) / sizeof(Virus);

void scan_file(char *filename) {
    FILE *file;
    char buffer[MAX_FILE_SIZE];
    int file_size;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        return;
    }

    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (file_size > MAX_FILE_SIZE) {
        printf("Error: File '%s' is too large to scan.\n", filename);
        fclose(file);
        return;
    }

    fread(buffer, file_size, 1, file);
    fclose(file);

    // Scan for viruses
    int i;
    for (i = 0; i < num_viruses; i++) {
        Virus *virus = &viruses[i];
        int j;
        for (j = 0; j < strlen(buffer) - virus->length + 1; j++) {
            if (strncmp(buffer + j, virus->signature, virus->length) == 0) {
                printf("Infection detected: %s\n", virus->name);
                return;
            }
        }
    }

    printf("%s\n", CLEAN_MESSAGE);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);

    return 0;
}