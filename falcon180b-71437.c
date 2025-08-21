//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUSES 10
#define VIRUS_NAME_LENGTH 50
#define FILE_NAME_LENGTH 100

typedef struct {
    char name[VIRUS_NAME_LENGTH];
    char file_name[FILE_NAME_LENGTH];
} virus;

virus viruses[MAX_VIRUSES];
int num_viruses;

void add_virus(char *name, char *file_name) {
    if (num_viruses >= MAX_VIRUSES) {
        printf("Error: Maximum number of viruses reached.\n");
        return;
    }
    strcpy(viruses[num_viruses].name, name);
    strcpy(viruses[num_viruses].file_name, file_name);
    num_viruses++;
}

int scan_file(char *file_name) {
    FILE *fp;
    char buffer[1024];
    int found_virus = 0;
    fp = fopen(file_name, "rb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", file_name);
        return 0;
    }
    while (fread(buffer, 1, 1024, fp) > 0) {
        int i;
        for (i = 0; i < num_viruses; i++) {
            if (memmem(buffer, 1024, viruses[i].name, strlen(viruses[i].name))!= NULL) {
                printf("Virus found: %s in file '%s'\n", viruses[i].name, file_name);
                found_virus = 1;
                break;
            }
        }
    }
    fclose(fp);
    return found_virus;
}

int main() {
    add_virus("EICAR Test Virus", "eicar.com");
    add_virus("MyDoom", "mydoom.exe");
    char file_name[FILE_NAME_LENGTH];
    while (1) {
        printf("Enter file name to scan: ");
        scanf("%s", file_name);
        if (scan_file(file_name) == 1) {
            printf("File is infected with a virus.\n");
        } else {
            printf("File is clean.\n");
        }
    }
    return 0;
}