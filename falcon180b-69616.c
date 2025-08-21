//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    char *signature;
} virus_t;

virus_t viruses[] = {
    {"MyDoom", "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"},
    {"Slammer", "helohelohelohelohelohelohelohelohelohelohelohelohelohelohelo"},
    {"CodeRed", "HELLOHELLOHELLOHELLOHELLOHELLOHELLOHELLOHELLOHELLOHELLOHELLOHELLO"},
    {"ILOVEYOU", "vbscript:LoveLetter(A,B,C,D,E,F,G):B"}
};

int num_viruses = sizeof(viruses) / sizeof(virus_t);

int scan_file(char *filename)
{
    FILE *fp;
    char buffer[1024];
    int i, j, k, found = 0;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        return -1;
    }

    while (fread(buffer, 1, 1024, fp)!= 0) {
        for (i = 0; i < num_viruses; i++) {
            j = 0;
            while (j < strlen(viruses[i].signature) && buffer[j] == viruses[i].signature[j]) {
                j++;
            }
            if (j == strlen(viruses[i].signature)) {
                printf("Virus found: %s\n", viruses[i].name);
                found = 1;
                break;
            }
        }
    }

    fclose(fp);
    return found;
}

int main(int argc, char *argv[])
{
    int i, num_files = 0, num_infected = 0;

    if (argc < 2) {
        printf("Usage: %s <file1> <file2>...\n", argv[0]);
        return 1;
    }

    for (i = 1; i < argc; i++) {
        if (scan_file(argv[i]) == 1) {
            num_infected++;
        }
        num_files++;
    }

    printf("Scanned %d files, found %d infected files.\n", num_files, num_infected);

    return 0;
}