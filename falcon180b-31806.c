//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VIRUS_LENGTH 100
#define MAX_FILE_LENGTH 10000

typedef struct {
    char *name;
    char *signature;
} virus_t;

virus_t viruses[] = {
    {"MyDoom", "mydoom.exe"},
    {"Sasser", "sasser.exe"},
    {"ILOVEYOU", "love-letter-for-you.txt.vbs"},
    {"CodeRed", "root.exe"},
    {"Melissa", "list.doc"},
    {"Stuxnet", "~WrM.exe"},
    {"WannaCry", "t.exe"},
    {"Petya", "dcrypt.exe"}
};

int num_viruses = sizeof(viruses) / sizeof(virus_t);

void scan_file(FILE *file, virus_t *virus) {
    char buffer[MAX_VIRUS_LENGTH];
    char *line = NULL;
    size_t len = 0;

    while ((line = fgets(buffer, MAX_VIRUS_LENGTH, file))!= NULL) {
        len = strlen(line);

        if (strstr(line, virus->signature)!= NULL) {
            printf("Virus found: %s\n", virus->name);
            exit(1);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    for (int i = 0; i < num_viruses; i++) {
        scan_file(file, &viruses[i]);
    }

    fclose(file);
    printf("No viruses found.\n");
    return 0;
}