//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_SIZE 256
#define MAX_VIRUS_SIZE 1024

typedef struct {
    char virus_name[MAX_VIRUS_SIZE];
    char virus_signature[MAX_VIRUS_SIZE];
} virus_t;

virus_t viruses[] = {
    { "EICAR", "X5O!P%@AP[4\\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*" },
    { "MyVirus", "This is a test virus." }
};

int num_viruses = sizeof(viruses) / sizeof(viruses[0]);

int scan_file(char *file_name) {
    FILE *file;
    char buffer[MAX_FILE_NAME_SIZE];
    int file_size;
    int i;

    file = fopen(file_name, "rb");
    if (file == NULL) {
        printf("Error: could not open file '%s'.\n", file_name);
        return -1;
    }

    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    while (fread(buffer, 1, MAX_FILE_NAME_SIZE, file) > 0) {
        for (i = 0; i < num_viruses; i++) {
            if (strstr(buffer, viruses[i].virus_signature)!= NULL) {
                printf("Virus found: %s\n", viruses[i].virus_name);
                return 1;
            }
        }
    }

    fclose(file);
    return 0;
}

int main(int argc, char **argv) {
    int i;

    printf("Antivirus Scanner\n");
    printf("=================\n");

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    for (i = 1; i < argc; i++) {
        scan_file(argv[i]);
    }

    return 0;
}