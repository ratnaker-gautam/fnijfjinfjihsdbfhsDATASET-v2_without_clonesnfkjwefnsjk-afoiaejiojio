//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUSES 10
#define MAX_VIRUS_NAME_LENGTH 50
#define MAX_FILE_NAME_LENGTH 100

struct virus {
    char name[MAX_VIRUS_NAME_LENGTH];
    char signature[MAX_FILE_NAME_LENGTH];
};

int num_viruses = 0;
struct virus viruses[MAX_VIRUSES];

void add_virus(char *name, char *signature) {
    if (num_viruses >= MAX_VIRUSES) {
        printf("Error: Maximum number of viruses reached.\n");
        return;
    }
    strcpy(viruses[num_viruses].name, name);
    strcpy(viruses[num_viruses].signature, signature);
    num_viruses++;
}

int scan_file(char *file_name) {
    FILE *fp = fopen(file_name, "rb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", file_name);
        return -1;
    }
    char buffer[MAX_FILE_NAME_LENGTH];
    fread(buffer, 1, MAX_FILE_NAME_LENGTH, fp);
    fclose(fp);
    int i;
    for (i = 0; i < num_viruses; i++) {
        if (strstr(buffer, viruses[i].signature)!= NULL) {
            printf("Virus found: %s\n", viruses[i].name);
            return 1;
        }
    }
    printf("No viruses found in file '%s'.\n", file_name);
    return 0;
}

int main() {
    add_virus("Black Death", "BD");
    add_virus("Bubonic Plague", "BP");
    add_virus("Cholera", "CH");
    add_virus("Consumption", "CN");
    add_virus("Dysentery", "DS");
    add_virus("Influenza", "IN");
    add_virus("Measles", "MS");
    add_virus("Smallpox", "SP");
    add_virus("Typhoid Fever", "TF");
    add_virus("Yellow Fever", "YF");

    char file_name[MAX_FILE_NAME_LENGTH];
    while (1) {
        printf("Enter file name to scan: ");
        scanf("%s", file_name);
        int result = scan_file(file_name);
        if (result == 1) {
            break;
        }
    }

    return 0;
}