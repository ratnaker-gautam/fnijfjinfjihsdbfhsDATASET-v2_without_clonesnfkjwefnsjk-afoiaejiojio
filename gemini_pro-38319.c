//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024 * 1024

struct file_info {
    char name[256];
    size_t size;
    time_t mtime;
};

struct file_backup_system {
    struct file_info files[MAX_FILES];
    int num_files;
    char backup_dir[256];
};

void init_backup_system(struct file_backup_system *bs, const char *backup_dir) {
    strcpy(bs->backup_dir, backup_dir);
    bs->num_files = 0;
}

int add_file(struct file_backup_system *bs, const char *filename) {
    if (bs->num_files >= MAX_FILES) {
        return -1;
    }

    struct stat st;
    if (stat(filename, &st) == -1) {
        return -1;
    }

    strcpy(bs->files[bs->num_files].name, filename);
    bs->files[bs->num_files].size = st.st_size;
    bs->files[bs->num_files].mtime = st.st_mtime;

    bs->num_files++;

    return 0;
}

int backup_files(struct file_backup_system *bs) {
    for (int i = 0; i < bs->num_files; i++) {
        char backup_file[256];
        sprintf(backup_file, "%s/%s.bak", bs->backup_dir, bs->files[i].name);

        FILE *src = fopen(bs->files[i].name, "rb");
        if (src == NULL) {
            return -1;
        }

        FILE *dst = fopen(backup_file, "wb");
        if (dst == NULL) {
            fclose(src);
            return -1;
        }

        char buffer[MAX_FILE_SIZE];
        size_t bytes_read;
        while ((bytes_read = fread(buffer, 1, MAX_FILE_SIZE, src)) > 0) {
            fwrite(buffer, 1, bytes_read, dst);
        }

        fclose(src);
        fclose(dst);
    }

    return 0;
}

int restore_files(struct file_backup_system *bs) {
    for (int i = 0; i < bs->num_files; i++) {
        char backup_file[256];
        sprintf(backup_file, "%s/%s.bak", bs->backup_dir, bs->files[i].name);

        FILE *src = fopen(backup_file, "rb");
        if (src == NULL) {
            return -1;
        }

        FILE *dst = fopen(bs->files[i].name, "wb");
        if (dst == NULL) {
            fclose(src);
            return -1;
        }

        char buffer[MAX_FILE_SIZE];
        size_t bytes_read;
        while ((bytes_read = fread(buffer, 1, MAX_FILE_SIZE, src)) > 0) {
            fwrite(buffer, 1, bytes_read, dst);
        }

        fclose(src);
        fclose(dst);
    }

    return 0;
}

int main() {
    struct file_backup_system bs;
    init_backup_system(&bs, "backup");

    add_file(&bs, "file1.txt");
    add_file(&bs, "file2.txt");
    add_file(&bs, "file3.txt");

    backup_files(&bs);

    // Simulate a file change
    FILE *f = fopen("file1.txt", "w");
    fprintf(f, "This is a new line of text added to file1.txt\n");
    fclose(f);

    restore_files(&bs);

    return 0;
}