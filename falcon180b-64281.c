//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 10000000 // 10MB
#define MAX_VIRUS_NAME_SIZE 100

#define VIRUS_COUNT 4

struct virus {
    char name[MAX_VIRUS_NAME_SIZE];
    char signature[MAX_FILE_SIZE];
};

struct virus viruses[VIRUS_COUNT] = {
    {"Trojan", "trojan_signature"},
    {"Worm", "worm_signature"},
    {"Adware", "adware_signature"},
    {"Spyware", "spyware_signature"}
};

int scan_file(FILE *file, struct virus virus) {
    char buffer[MAX_FILE_SIZE];
    int buffer_size = fread(buffer, 1, MAX_FILE_SIZE, file);
    if (buffer_size == 0) {
        return 0;
    }

    int signature_size = strlen(virus.signature);
    int offset = 0;
    while (offset < buffer_size - signature_size) {
        int match_count = 0;
        for (int i = 0; i < signature_size; i++) {
            if (tolower(buffer[offset + i]) == tolower(virus.signature[i])) {
                match_count++;
            }
        }
        if (match_count == signature_size) {
            printf("Virus found: %s\n", virus.name);
            return 1;
        }
        offset++;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s file_path virus_name\n", argv[0]);
        return 1;
    }

    char *file_path = argv[1];
    char *virus_name = argv[2];

    FILE *file = fopen(file_path, "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    int virus_index = -1;
    for (int i = 0; i < VIRUS_COUNT; i++) {
        if (strcmp(viruses[i].name, virus_name) == 0) {
            virus_index = i;
            break;
        }
    }

    if (virus_index == -1) {
        printf("Virus not found.\n");
        fclose(file);
        return 1;
    }

    scan_file(file, viruses[virus_index]);

    fclose(file);
    return 0;
}