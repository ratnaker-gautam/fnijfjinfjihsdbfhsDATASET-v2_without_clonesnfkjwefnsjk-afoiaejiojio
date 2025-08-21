//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024) // 1 MB

typedef struct {
    char name[100];
    char content[MAX_FILE_SIZE];
} File;

void backup_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: File not found.\n");
        return;
    }

    File file;
    memset(&file, 0, sizeof(file));

    char c;
    int index = 0;
    while ((c = fgetc(fp))!= EOF) {
        if (index >= MAX_FILE_SIZE) {
            printf("Error: File too large.\n");
            fclose(fp);
            return;
        }

        file.content[index++] = c;
    }

    strcpy(file.name, filename);
    FILE *backup_fp = fopen("backup.txt", "a");
    if (backup_fp == NULL) {
        printf("Error: Backup file not found.\n");
        fclose(fp);
        return;
    }

    fwrite(&file, sizeof(file), 1, backup_fp);
    fclose(fp);
    fclose(backup_fp);

    printf("File backed up successfully.\n");
}

void restore_file(const char *filename) {
    FILE *fp = fopen("backup.txt", "r");
    if (fp == NULL) {
        printf("Error: Backup file not found.\n");
        return;
    }

    File file;
    memset(&file, 0, sizeof(file));

    while (fread(&file, sizeof(file), 1, fp) == 1) {
        if (strcmp(file.name, filename) == 0) {
            FILE *restore_fp = fopen(filename, "w");
            if (restore_fp == NULL) {
                printf("Error: File not found.\n");
                fclose(fp);
                return;
            }

            int index = 0;
            while (index < strlen(file.content)) {
                fprintf(restore_fp, "%c", file.content[index++]);
            }

            fclose(restore_fp);
            printf("File restored successfully.\n");
            fclose(fp);
            return;
        }
    }

    printf("File not found in backup.\n");
    fclose(fp);
}

int main() {
    char choice;
    while (1) {
        printf("1. Backup file\n");
        printf("2. Restore file\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                printf("Enter file name: ");
                char filename[100];
                scanf("%s", filename);
                backup_file(filename);
                break;
            case '2':
                printf("Enter file name: ");
                scanf("%s", filename);
                restore_file(filename);
                break;
            case '3':
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}