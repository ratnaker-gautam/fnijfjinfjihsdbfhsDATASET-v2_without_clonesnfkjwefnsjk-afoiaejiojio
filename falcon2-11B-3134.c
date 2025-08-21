//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILE_NAME 10

struct File {
    char name[MAX_FILE_NAME];
    int size;
};

struct Files {
    struct File files[10];
    int numFiles;
};

void readFile(struct Files* files, char* filename) {
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        printf("Error opening file %s\n", filename);
        return;
    }
    
    char buf[100];
    while (fgets(buf, sizeof(buf), fp)) {
        strncpy(files->files[files->numFiles].name, buf, MAX_FILE_NAME);
        files->files[files->numFiles].size = strlen(buf);
        files->numFiles++;
    }
    
    fclose(fp);
}

void writeFile(struct Files* files, char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        printf("Error opening file %s\n", filename);
        return;
    }
    
    for (int i = 0; i < files->numFiles; i++) {
        fprintf(fp, "%s\n", files->files[i].name);
    }
    
    fclose(fp);
}

int main() {
    struct Files files;
    files.numFiles = 0;
    
    readFile(&files, "input.txt");
    writeFile(&files, "output.txt");
    
    for (int i = 0; i < files.numFiles; i++) {
        printf("File %s, size %d\n", files.files[i].name, files.files[i].size);
    }
    
    return 0;
}