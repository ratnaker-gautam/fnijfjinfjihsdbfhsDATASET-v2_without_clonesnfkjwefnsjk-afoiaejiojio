//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 100

struct file_info {
    char name[MAX_FILE_NAME];
    char source_path[MAX_FILE_NAME];
    char dest_path[MAX_FILE_NAME];
    int status;
};

void read_files(struct file_info files[], int count) {
    FILE *fp;
    char line[MAX_FILE_NAME];

    for (int i = 0; i < count; i++) {
        strcpy(files[i].name, "");
        strcpy(files[i].source_path, "");
        strcpy(files[i].dest_path, "");
        files[i].status = 0;

        fp = fopen("file_list.txt", "r");
        if (fp == NULL) {
            printf("Error: Unable to open file_list.txt\n");
            exit(1);
        }

        while (fgets(line, MAX_FILE_NAME, fp)!= NULL) {
            if (strlen(line) > 0) {
                strcpy(files[i].name, strtok(line, ","));
                strcpy(files[i].source_path, strtok(NULL, ","));
                strcpy(files[i].dest_path, strtok(NULL, ","));

                if (strcmp(files[i].source_path, "") == 0 || strcmp(files[i].dest_path, "") == 0) {
                    printf("Error: Invalid file path in file_list.txt\n");
                    exit(1);
                }

                files[i].status = 1;
                break;
            }
        }

        fclose(fp);
    }
}

void synchronize_files(struct file_info files[], int count) {
    for (int i = 0; i < count; i++) {
        if (files[i].status == 1) {
            if (strcmp(files[i].source_path, files[i].dest_path)!= 0) {
                char command[MAX_FILE_NAME];
                strcpy(command, "cp -f ");
                strcat(command, files[i].source_path);
                strcat(command, " ");
                strcat(command, files[i].dest_path);
                system(command);
            }
        }
    }
}

void write_log(struct file_info files[], int count) {
    FILE *fp;
    time_t now = time(NULL);
    char filename[MAX_FILE_NAME];
    strcpy(filename, "synchronize_log_");
    strcat(filename, ctime(&now));
    strcat(filename, ".txt");

    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: Unable to open log file\n");
        exit(1);
    }

    for (int i = 0; i < count; i++) {
        if (files[i].status == 1) {
            fprintf(fp, "Synchronized file: %s\n", files[i].name);
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    struct file_info files[MAX_FILES];
    int count;

    read_files(files, MAX_FILES);
    count = 0;

    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].status == 1) {
            count++;
        }
    }

    synchronize_files(files, count);
    write_log(files, count);

    return 0;
}