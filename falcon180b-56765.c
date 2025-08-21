//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_VIRUSES 10
#define MAX_FILE_SIZE 1024
#define MAX_SCAN_TIME 60

typedef struct {
    char name[20];
    char signature[20];
} Virus;

int num_viruses = 0;
Virus viruses[MAX_VIRUSES];

int add_virus(char* name, char* signature) {
    if (num_viruses >= MAX_VIRUSES) {
        return -1;
    }

    strncpy(viruses[num_viruses].name, name, 20);
    strncpy(viruses[num_viruses].signature, signature, 20);

    num_viruses++;

    return 0;
}

int scan_file(char* filename) {
    FILE* file = fopen(filename, "rb");

    if (file == NULL) {
        return -1;
    }

    char buffer[MAX_FILE_SIZE];
    time_t start_time = time(NULL);
    int file_size = 0;

    while (fread(buffer, sizeof(char), MAX_FILE_SIZE, file) > 0) {
        file_size += MAX_FILE_SIZE;

        if (time(NULL) - start_time > MAX_SCAN_TIME) {
            return -2;
        }

        for (int i = 0; i < num_viruses; i++) {
            int j = 0;

            while (j < file_size - strlen(viruses[i].signature) &&
                  !strncasecmp(buffer + j, viruses[i].signature, strlen(viruses[i].signature))) {
                j += strlen(viruses[i].signature);
            }

            if (j == file_size - strlen(viruses[i].signature)) {
                printf("Virus '%s' found in file '%s'\n", viruses[i].name, filename);
                return -3;
            }
        }
    }

    fclose(file);

    return 0;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return -1;
    }

    add_virus("Trojan Horse", "Trojan");
    add_virus("Worm", "Worm");
    add_virus("Backdoor", "Backdoor");

    int result = scan_file(argv[1]);

    if (result == 0) {
        printf("File '%s' is clean.\n", argv[1]);
    }

    return result;
}