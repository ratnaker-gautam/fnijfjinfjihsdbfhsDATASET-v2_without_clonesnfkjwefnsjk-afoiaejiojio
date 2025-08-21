//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUSES 1000
#define MAX_VIRUS_NAME_LEN 100

typedef struct {
    char name[MAX_VIRUS_NAME_LEN];
    char signature[MAX_VIRUS_NAME_LEN];
} Virus;

int num_viruses = 0;
Virus viruses[MAX_VIRUSES];

void add_virus(char* name, char* signature) {
    if(num_viruses >= MAX_VIRUSES) {
        printf("Error: Too many viruses.\n");
        return;
    }
    strcpy(viruses[num_viruses].name, name);
    strcpy(viruses[num_viruses].signature, signature);
    num_viruses++;
}

int scan_file(FILE* file) {
    char buffer[1024];
    size_t bytes_read;
    int virus_found = 0;

    while((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for(int i = 0; i < num_viruses; i++) {
            Virus* virus = &viruses[i];
            char* signature = virus->signature;
            size_t signature_len = strlen(signature);

            for(int j = 0; j < bytes_read - signature_len + 1; j++) {
                if(memcmp(buffer + j, signature, signature_len) == 0) {
                    printf("Virus found: %s\n", virus->name);
                    virus_found = 1;
                    break;
                }
            }
        }
    }

    return virus_found;
}

int main(int argc, char** argv) {
    if(argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "rb");
    if(file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    int virus_found = scan_file(file);

    fclose(file);

    if(!virus_found) {
        printf("No viruses found.\n");
    }

    return 0;
}