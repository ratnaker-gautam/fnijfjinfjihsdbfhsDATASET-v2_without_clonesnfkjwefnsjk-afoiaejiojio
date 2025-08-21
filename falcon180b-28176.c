//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_LINE_LEN 1000

typedef struct {
    char *name;
    int is_virus;
} VirusDef;

VirusDef viruses[] = {
    {"EICAR-Test-File", 1},
    {"WannaCry", 1},
    {"Petya", 1},
    {"Locky", 1},
    {"CryptoLocker", 1},
    {"TeslaCrypt", 1},
    {"Ransomware", 1},
    {"ILOVEYOU", 1},
    {"MyDoom", 1},
    {"Melissa", 1},
    {NULL, 0}
};

void read_file(FILE *fp, char *buf, int max_len) {
    int len;
    while ((len = fread(buf, 1, max_len, fp)) > 0) {
        buf[len] = '\0';
        process_line(buf);
        memset(buf, 0, max_len);
    }
}

void process_line(char *line) {
    int i, j;
    for (i = 0; i < sizeof(viruses) / sizeof(VirusDef); i++) {
        if (strstr(line, viruses[i].name)) {
            printf("Virus found: %s\n", viruses[i].name);
            exit(1);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char buf[MAX_LINE_LEN];
    read_file(fp, buf, MAX_LINE_LEN);

    fclose(fp);
    return 0;
}