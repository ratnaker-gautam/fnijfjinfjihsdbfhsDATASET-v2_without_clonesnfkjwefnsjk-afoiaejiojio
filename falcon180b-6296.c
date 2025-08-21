//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>

#define MAX_FILE_SIZE (1024*1024*10)
#define VIRUS_SIGNATURE "EICAR-STANDARD-ANTIVIRUS-TEST-FILE!"

typedef struct {
    char *filename;
    FILE *fp;
    unsigned char buffer[1024];
    unsigned int filesize;
    unsigned int lines;
    unsigned int infected;
} FileInfo;

void *read_file_thread(void *arg) {
    FileInfo *file_info = (FileInfo *)arg;
    char ch;
    unsigned int i = 0;

    while (fread(file_info->buffer, 1, 1024, file_info->fp) > 0) {
        for (i = 0; i < 1024; i++) {
            ch = tolower(file_info->buffer[i]);

            if (ch == VIRUS_SIGNATURE[i % strlen(VIRUS_SIGNATURE)]) {
                file_info->infected = 1;
                break;
            }
        }
    }

    pthread_exit(NULL);
}

int is_infected(FileInfo *file_info) {
    return file_info->infected;
}

int main(int argc, char *argv[]) {
    pthread_t thread_id;
    FileInfo file_info;
    int i, j;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file_info.filename = argv[1];
    file_info.fp = fopen(file_info.filename, "rb");

    if (file_info.fp == NULL) {
        printf("Error: Cannot open file '%s'.\n", file_info.filename);
        exit(1);
    }

    fseek(file_info.fp, 0, SEEK_END);
    file_info.filesize = ftell(file_info.fp);

    if (file_info.filesize > MAX_FILE_SIZE) {
        printf("Error: File is too large.\n");
        exit(1);
    }

    rewind(file_info.fp);
    file_info.lines = 0;
    file_info.infected = 0;

    pthread_create(&thread_id, NULL, read_file_thread, &file_info);
    pthread_join(thread_id, NULL);

    if (is_infected(&file_info)) {
        printf("File '%s' is infected with the EICAR test virus.\n", file_info.filename);
    } else {
        printf("File '%s' is clean.\n", file_info.filename);
    }

    fclose(file_info.fp);
    exit(0);
}