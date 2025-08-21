//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1000

struct File {
    char name[50];
    char data[MAX_FILE_SIZE];
    int size;
};

struct BackupSystem {
    struct File files[MAX_FILES];
    int numFiles;
    char backupFileName[50];
};

void initBackupSystem(struct BackupSystem *bs) {
    bs->numFiles = 0;
    strcpy(bs->backupFileName, "backup.dat");
}

void addFile(struct BackupSystem *bs, char *fileName) {
    FILE *fp = fopen(fileName, "rb");
    if (!fp) {
        printf("Error opening file %s\n", fileName);
        return;
    }
    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    rewind(fp);
    if (size > MAX_FILE_SIZE) {
        printf("File %s is too large\n", fileName);
        fclose(fp);
        return;
    }
    struct File *file = &bs->files[bs->numFiles++];
    strcpy(file->name, fileName);
    file->size = size;
    fread(file->data, 1, size, fp);
    fclose(fp);
}

void createBackup(struct BackupSystem *bs) {
    FILE *fp = fopen(bs->backupFileName, "wb");
    if (!fp) {
        printf("Error creating backup file\n");
        return;
    }
    fwrite(&bs->numFiles, sizeof(int), 1, fp);
    for (int i = 0; i < bs->numFiles; i++) {
        struct File *file = &bs->files[i];
        fwrite(file->name, strlen(file->name) + 1, 1, fp);
        fwrite(&file->size, sizeof(int), 1, fp);
        fwrite(file->data, file->size, 1, fp);
    }
    fclose(fp);
}

void restoreBackup(struct BackupSystem *bs) {
    FILE *fp = fopen(bs->backupFileName, "rb");
    if (!fp) {
        printf("Error opening backup file\n");
        return;
    }
    fread(&bs->numFiles, sizeof(int), 1, fp);
    for (int i = 0; i < bs->numFiles; i++) {
        struct File *file = &bs->files[i];
        fread(file->name, strlen(file->name) + 1, 1, fp);
        fread(&file->size, sizeof(int), 1, fp);
        fread(file->data, file->size, 1, fp);
        FILE *fp2 = fopen(file->name, "wb");
        if (!fp2) {
            printf("Error creating restored file %s\n", file->name);
            continue;
        }
        fwrite(file->data, file->size, 1, fp2);
        fclose(fp2);
    }
    fclose(fp);
}

int main() {
    struct BackupSystem bs;
    initBackupSystem(&bs);
    addFile(&bs, "file1.txt");
    addFile(&bs, "file2.txt");
    addFile(&bs, "file3.txt");
    createBackup(&bs);
    restoreBackup(&bs);
    return 0;
}