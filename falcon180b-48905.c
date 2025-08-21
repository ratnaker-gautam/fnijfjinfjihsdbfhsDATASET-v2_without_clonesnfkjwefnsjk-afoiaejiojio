//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VIRUS_SIGNATURE "I am a virus!"
#define FILE_BUFFER_SIZE 1024

int is_virus(char *file_contents) {
    int virus_found = 0;
    char *signature = VIRUS_SIGNATURE;
    char *token = strtok(file_contents, " ");

    while (token!= NULL) {
        if (strcmp(token, signature) == 0) {
            virus_found = 1;
            break;
        }
        token = strtok(NULL, " ");
    }

    return virus_found;
}

void scan_file(char *file_name) {
    FILE *fp;
    char file_contents[FILE_BUFFER_SIZE];
    int file_size = 0;

    fp = fopen(file_name, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", file_name);
        return;
    }

    while (fgets(file_contents + file_size, FILE_BUFFER_SIZE - file_size, fp)!= NULL) {
        file_size += strlen(file_contents + file_size);
    }

    fclose(fp);

    if (is_virus(file_contents)) {
        printf("Virus found in file %s\n", file_name);
    } else {
        printf("File %s is clean\n", file_name);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);

    return 0;
}