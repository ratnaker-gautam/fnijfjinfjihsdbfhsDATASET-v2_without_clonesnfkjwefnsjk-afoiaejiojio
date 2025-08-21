//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_VIRUS_LENGTH 1000
#define MAX_FILE_SIZE (1024*1024*10) // 10 MB

typedef struct {
    char name[MAX_VIRUS_LENGTH];
    int length;
} virus;

virus viruses[] = {
    {"WannaCry", 9},
    {"Petya", 5},
    {"Locky", 5},
    {"Cerber", 6},
    {"TeslaCrypt", 10},
    {"Cryptolocker", 11},
    {"Dridex", 6},
    {"Zbot", 4},
    {"Nemucod", 7},
    {"Emotet", 7}
};

int num_viruses = sizeof(viruses)/sizeof(virus);

int is_virus(char* file_data, int file_size) {
    int i;
    for (i=0; i<num_viruses; i++) {
        int virus_length = viruses[i].length;
        if (file_size >= virus_length &&!strncasecmp(file_data, viruses[i].name, virus_length)) {
            return 1;
        }
    }
    return 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    char file_data[MAX_FILE_SIZE];
    int file_size = fread(file_data, 1, MAX_FILE_SIZE, file);
    fclose(file);

    if (is_virus(file_data, file_size)) {
        printf("Virus found: %s\n", argv[1]);
    } else {
        printf("No virus found in %s\n", argv[1]);
    }

    return 0;
}