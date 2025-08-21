//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024)
#define MAX_VIRUS_NAME_LENGTH 50
#define MAX_VIRUS_SIZE 100

typedef struct {
    char name[MAX_VIRUS_NAME_LENGTH];
    int size;
} virus_t;

void scan_file(FILE *file, virus_t viruses[], int num_viruses) {
    char buffer[MAX_FILE_SIZE];
    int buffer_size = fread(buffer, 1, MAX_FILE_SIZE, file);

    if (buffer_size <= 0) {
        return;
    }

    for (int i = 0; i < num_viruses; i++) {
        int j = 0;
        while (j < buffer_size && j < viruses[i].size) {
            if (buffer[j]!= viruses[i].name[j]) {
                break;
            }
            j++;
        }
        if (j == viruses[i].size) {
            printf("Virus found: %s\n", viruses[i].name);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    virus_t viruses[] = {
        {"EICAR", 68},
        {"WannaCry", 67},
        {"Petya", 66}
    };
    int num_viruses = sizeof(viruses) / sizeof(virus_t);

    scan_file(file, viruses, num_viruses);

    fclose(file);
    return 0;
}