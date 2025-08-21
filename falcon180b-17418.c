//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VIRUS_COUNT 5
#define FILE_COUNT 10
#define FILE_SIZE 100

typedef struct {
    char name[20];
    char content[FILE_SIZE];
} File;

typedef struct {
    char name[20];
    char signature[20];
} Virus;

File files[FILE_COUNT];
Virus viruses[VIRUS_COUNT];

void generateFiles() {
    int i;
    for(i=0; i<FILE_COUNT; i++) {
        sprintf(files[i].name, "file%d.txt", i+1);
        sprintf(files[i].content, "This is the content of file %d.", i+1);
    }
}

void generateViruses() {
    int i;
    for(i=0; i<VIRUS_COUNT; i++) {
        sprintf(viruses[i].name, "virus%d.txt", i+1);
        sprintf(viruses[i].signature, "This is the signature of virus %d.", i+1);
    }
}

int scanFile(File file, Virus virus) {
    int i, j;
    for(i=0, j=0; i<strlen(file.content) && j<strlen(virus.signature); i++, j++) {
        if(file.content[i]!= virus.signature[j]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int i, j;
    generateFiles();
    generateViruses();

    printf("Scanning files...\n");
    for(i=0; i<FILE_COUNT; i++) {
        for(j=0; j<VIRUS_COUNT; j++) {
            if(scanFile(files[i], viruses[j])) {
                printf("File %s is infected with virus %s.\n", files[i].name, viruses[j].name);
            }
        }
    }

    return 0;
}