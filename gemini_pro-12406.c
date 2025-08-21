//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1024

typedef struct {
    char *name;
    char *description;
    char *signature;
} virus;

virus viruses[] = {
    { "Virus A", "A simple virus that infects executable files.", "55 AA 55 AA" },
    { "Virus B", "A more complex virus that infects boot sectors.", "FF FF FF FF FF" },
    { "Virus C", "A very dangerous virus that can corrupt data files.", "12 34 56 78 90" }
};

int num_viruses = sizeof(viruses) / sizeof(virus);

int scan_file(char *filename) {
    FILE *fp;
    char buffer[MAX_STR_LEN];
    int i;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        return -1;
    }

    while (fgets(buffer, MAX_STR_LEN, fp) != NULL) {
        for (i = 0; i < num_viruses; i++) {
            if (strstr(buffer, viruses[i].signature) != NULL) {
                fclose(fp);
                return i;
            }
        }
    }

    fclose(fp);
    return -1;
}

int main(int argc, char **argv) {
    int i, result;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    for (i = 1; i < argc; i++) {
        result = scan_file(argv[i]);
        if (result == -1) {
            printf("%s: No virus found.\n", argv[i]);
        } else {
            printf("%s: Infected with virus %s (%s).\n", argv[i], viruses[result].name, viruses[result].description);
        }
    }

    return 0;
}