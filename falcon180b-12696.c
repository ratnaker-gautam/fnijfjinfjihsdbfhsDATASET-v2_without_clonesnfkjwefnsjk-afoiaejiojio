//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 100
#define MAX_BACKUP_DIR_LEN 100

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    time_t last_modified;
} file_t;

typedef struct {
    char backup_dir[MAX_BACKUP_DIR_LEN];
    file_t files[MAX_FILES];
    int num_files;
} backup_system_t;

void backup_system_init(backup_system_t *bs, const char *backup_dir) {
    strcpy(bs->backup_dir, backup_dir);
    bs->num_files = 0;
}

void backup_system_add_file(backup_system_t *bs, const char *file_name) {
    if (bs->num_files >= MAX_FILES) {
        printf("Error: backup system is full.\n");
        return;
    }

    strcpy(bs->files[bs->num_files].file_name, file_name);
    bs->files[bs->num_files].last_modified = time(NULL);
    bs->num_files++;
}

void backup_system_backup(backup_system_t *bs) {
    char dest_file_name[MAX_FILE_NAME_LEN];
    FILE *dest_file;

    for (int i = 0; i < bs->num_files; i++) {
        sprintf(dest_file_name, "%s/%s_%ld.bak", bs->backup_dir, bs->files[i].file_name, bs->files[i].last_modified);

        dest_file = fopen(dest_file_name, "wb");
        if (dest_file == NULL) {
            printf("Error: could not create backup file '%s'.\n", dest_file_name);
            continue;
        }

        FILE *src_file = fopen(bs->files[i].file_name, "rb");
        if (src_file == NULL) {
            printf("Error: could not open source file '%s'.\n", bs->files[i].file_name);
            fclose(dest_file);
            continue;
        }

        char buffer[4096];
        while (fread(buffer, sizeof(char), sizeof(buffer), src_file) > 0) {
            fwrite(buffer, sizeof(char), sizeof(buffer), dest_file);
        }

        fclose(src_file);
        fclose(dest_file);
    }
}

int main() {
    backup_system_t bs;
    backup_system_init(&bs, "/path/to/backup/dir");

    backup_system_add_file(&bs, "/path/to/file1.txt");
    backup_system_add_file(&bs, "/path/to/file2.txt");

    backup_system_backup(&bs);

    return 0;
}