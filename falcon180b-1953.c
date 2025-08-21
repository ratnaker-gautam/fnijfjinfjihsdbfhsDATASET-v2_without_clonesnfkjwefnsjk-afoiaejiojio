//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_FILES 100
#define MAX_NUM_LINES 1000

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    int num_lines;
    char *lines[MAX_NUM_LINES];
} File;

void read_file(File *file, FILE *fp) {
    char line[MAX_LINE_LENGTH];
    int num_lines = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (num_lines >= MAX_NUM_LINES) {
            printf("Error: File exceeds maximum number of lines.\n");
            exit(1);
        }
        file->lines[num_lines++] = strdup(line);
    }

    file->num_lines = num_lines;
}

void write_file(File *file, FILE *fp) {
    int i;

    for (i = 0; i < file->num_lines; i++) {
        fprintf(fp, "%s", file->lines[i]);
    }
}

void backup_file(char *file_name) {
    FILE *fp_in, *fp_out;
    File file;

    strcpy(file.file_name, file_name);
    fp_in = fopen(file_name, "r");
    if (fp_in == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    read_file(&file, fp_in);
    fclose(fp_in);

    strcat(file.file_name, ".bak");
    fp_out = fopen(file.file_name, "w");
    if (fp_out == NULL) {
        printf("Error: Unable to create backup file.\n");
        exit(1);
    }

    write_file(&file, fp_out);
    fclose(fp_out);

    printf("Backup of %s created.\n", file_name);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <file_name> <backup_file_name>\n", argv[0]);
        exit(1);
    }

    backup_file(argv[1]);

    return 0;
}