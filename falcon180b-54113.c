//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VIRUS_NAME 100
#define MAX_FILE_NAME 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char name[MAX_VIRUS_NAME];
    char signature[MAX_LINE_LENGTH];
} Virus;

int load_virus_database(Virus *viruses, int *count) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int i = 0;

    fp = fopen("virus_database.txt", "r");
    if (fp == NULL) {
        printf("Error loading virus database.\n");
        return -1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (i >= *count) {
            printf("Error: Virus database too large.\n");
            fclose(fp);
            return -1;
        }
        strcpy(viruses[i].name, line);
        i++;
    }

    fclose(fp);
    *count = i;
    return 0;
}

int scan_file(FILE *fp, Virus *viruses, int count) {
    char line[MAX_LINE_LENGTH];
    char file_name[MAX_FILE_NAME];
    int file_size = 0;
    int line_number = 1;
    int virus_found = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        file_size += strlen(line);
        line_number++;

        for (int i = 0; i < count; i++) {
            if (strstr(line, viruses[i].signature)!= NULL) {
                printf("Virus found in file '%s' at line %d.\n", file_name, line_number);
                virus_found = 1;
                break;
            }
        }

        if (virus_found) {
            break;
        }
    }

    if (!virus_found) {
        printf("No virus found in file '%s'.\n", file_name);
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return -1;
    }

    FILE *fp;
    Virus viruses[100];
    int virus_count = 0;

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return -1;
    }

    load_virus_database(viruses, &virus_count);

    scan_file(fp, viruses, virus_count);

    fclose(fp);

    return 0;
}