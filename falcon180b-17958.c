//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1024*1024*10
#define MAX_VIRUS_NAME_LEN 1024

typedef struct {
    char *name;
    int length;
} virus;

int scan_file(FILE *fp, virus *viruses, int virus_count) {
    char buffer[MAX_FILE_SIZE];
    int i, j, k, count, len;
    char *line;

    while ((count = fread(buffer, 1, MAX_FILE_SIZE, fp)) > 0) {
        for (i = 0; i < count; i++) {
            if (isalpha(buffer[i])) {
                line = &buffer[i];
                len = strlen(line);
                for (j = 0; j < virus_count; j++) {
                    if (len >= viruses[j].length) {
                        if (strncasecmp(line, viruses[j].name, viruses[j].length) == 0) {
                            printf("Virus found: %s\n", viruses[j].name);
                            return 1;
                        }
                    }
                }
            }
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char *filename;
    virus viruses[] = {{"Worm.Mydoom", 12}, {"Worm.Sasser", 12}, {"Backdoor.SubSeven", 18}};
    int virus_count = sizeof(viruses)/sizeof(viruses[0]);

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    filename = argv[1];
    fp = fopen(filename, "rb");

    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        return 1;
    }

    if (scan_file(fp, viruses, virus_count)) {
        printf("File is infected.\n");
    } else {
        printf("File is clean.\n");
    }

    fclose(fp);

    return 0;
}