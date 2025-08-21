//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1000000)
#define MAX_VIRUS_COUNT (100)
#define VIRUS_LENGTH (1024)

typedef struct {
    char file_name[MAX_FILE_SIZE];
    char virus_name[MAX_FILE_SIZE];
    int virus_count;
} Virus;

void read_virus_file(char *filename, Virus *viruses, int *count) {
    FILE *fp;
    char line[VIRUS_LENGTH];
    int i = 0;

    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: Cannot open %s\n", filename);
        exit(1);
    }

    while (fgets(line, VIRUS_LENGTH, fp)!= NULL) {
        if (i >= MAX_VIRUS_COUNT) {
            printf("Error: Too many viruses in %s\n", filename);
            exit(1);
        }
        strcpy(viruses[i].virus_name, line);
        i++;
    }

    fclose(fp);

    *count = i;
}

void scan_file(char *filename, Virus *viruses, int count) {
    FILE *fp;
    char buffer[MAX_FILE_SIZE];
    int i = 0;

    fp = fopen(filename, "rb");

    if (fp == NULL) {
        printf("Error: Cannot open %s\n", filename);
        exit(1);
    }

    while (fread(buffer, 1, MAX_FILE_SIZE, fp) > 0) {
        for (i = 0; i < count; i++) {
            if (strstr(buffer, viruses[i].virus_name)!= NULL) {
                printf("%s is infected with %s\n", filename, viruses[i].virus_name);
                exit(1);
            }
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    Virus viruses[MAX_VIRUS_COUNT];
    int virus_count;

    if (argc < 3) {
        printf("Usage: %s <virus_file> <file_to_scan>\n", argv[0]);
        exit(1);
    }

    read_virus_file(argv[1], viruses, &virus_count);

    scan_file(argv[2], viruses, virus_count);

    printf("%s is clean.\n", argv[2]);

    return 0;
}