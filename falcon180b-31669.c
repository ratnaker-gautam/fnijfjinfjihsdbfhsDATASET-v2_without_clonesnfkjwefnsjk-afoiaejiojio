//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1024 * 1024 * 10 // 10MB

typedef struct {
    char *name;
    char *signature;
} virus_t;

virus_t viruses[] = {
    {"MyDoom", "mydoom.exe"},
    {"Sasser", "sasser.exe"},
    {"Stuxnet", "stuxnet.exe"},
    {"ILOVEYOU", "loveletter.exe"},
    {"Melissa", "melissa.exe"},
    {"Petya", "petya.exe"}
};

int num_viruses = sizeof(viruses) / sizeof(virus_t);

void scan_file(FILE *fp, char *filename) {
    char buffer[MAX_FILE_SIZE];
    char *ptr;
    int file_size = 0;

    while (fgets(buffer, MAX_FILE_SIZE, fp)!= NULL) {
        file_size += strlen(buffer);

        if (file_size > MAX_FILE_SIZE) {
            printf("File %s is too large to scan.\n", filename);
            return;
        }

        ptr = strtok(buffer, "\r\n");
        while (ptr!= NULL) {
            int i;

            for (i = 0; i < num_viruses; i++) {
                if (strcasecmp(ptr, viruses[i].signature) == 0) {
                    printf("Virus %s found in file %s.\n", viruses[i].name, filename);
                    return;
                }
            }

            ptr = strtok(NULL, "\r\n");
        }
    }

    printf("File %s is clean.\n", filename);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s.\n", argv[1]);
        exit(1);
    }

    scan_file(fp, argv[1]);

    fclose(fp);
    return 0;
}