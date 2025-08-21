//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <sys/types.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_FILE_SIZE (1024 * 1024)
#define MAX_FILE_NAME_LEN 1024
#define SECTOR_SIZE 512

typedef struct {
    uint32_t offset;
    uint32_t size;
} file_record;

static int recover_file(const char *fname, FILE *fp, const file_record *record)
{
    int fd;
    char buf[SECTOR_SIZE];
    uint32_t i, pos;

    fd = open(fname, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    pos = record->offset * SECTOR_SIZE;
    fseek(fp, pos, SEEK_SET);

    for (i = 0; i < record->size; i++) {
        if (fread(buf, SECTOR_SIZE, 1, fp) != 1) {
            perror("fread");
            close(fd);
            return -1;
        }

        if (write(fd, buf, SECTOR_SIZE) != SECTOR_SIZE) {
            perror("write");
            close(fd);
            return -1;
        }
    }

    close(fd);
    return 0;
}

int main(int argc, char **argv)
{
    FILE *fp;
    char fname[MAX_FILE_NAME_LEN];
    file_record record;
    int i, num_files;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    if (fread(&record, sizeof(file_record), 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        return EXIT_FAILURE;
    }

    num_files = record.size;

    for (i = 0; i < num_files; i++) {
        if (fread(&record, sizeof(file_record), 1, fp) != 1) {
            perror("fread");
            fclose(fp);
            return EXIT_FAILURE;
        }

        snprintf(fname, sizeof(fname), "recovered_%03d", i);
        if (recover_file(fname, fp, &record) < 0) {
            fclose(fp);
            return EXIT_FAILURE;
        }
    }

    fclose(fp);
    return EXIT_SUCCESS;
}