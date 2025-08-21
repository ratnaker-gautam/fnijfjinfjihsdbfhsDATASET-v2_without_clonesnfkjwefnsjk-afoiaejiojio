//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <openssl/md5.h>

#define MAX_FILES 100
#define BUFFER_SIZE 1024
#define BACKUP_DIR "backup"
#define CHECKSUM_FILE "checksum.txt"

void create_backup_dir() {
    struct stat st;
    if (stat(BACKUP_DIR, &st) == -1) {
        if (mkdir(BACKUP_DIR, 0700) != 0) {
            perror("Failed to create backup directory");
            exit(EXIT_FAILURE);
        }
    }
}

void calculate_md5(const char *filename, unsigned char *digest) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file for MD5");
        exit(EXIT_FAILURE);
    }
    
    MD5_CTX md5Context;
    MD5_Init(&md5Context);
    
    unsigned char data[BUFFER_SIZE];
    size_t bytesRead;
    while ((bytesRead = fread(data, 1, BUFFER_SIZE, file)) != 0) {
        MD5_Update(&md5Context, data, bytesRead);
    }
    
    MD5_Final(digest, &md5Context);
    fclose(file);
}

void backup_file(const char *filename) {
    char backup_path[256];
    snprintf(backup_path, sizeof(backup_path), "%s/%s.bak", BACKUP_DIR, filename);
    
    FILE *source = fopen(filename, "rb");
    if (!source) {
        perror("Source file open error");
        return;
    }
    
    FILE *dest = fopen(backup_path, "wb");
    if (!dest) {
        perror("Destination file open error");
        fclose(source);
        return;
    }
    
    char buffer[BUFFER_SIZE];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, source)) > 0) {
        fwrite(buffer, 1, bytesRead, dest);
    }
    
    fclose(source);
    fclose(dest);
    printf("Backup of %s created as %s\n", filename, backup_path);
}

void write_checksum(const char *filename, unsigned char *digest) {
    FILE *file = fopen(CHECKSUM_FILE, "a");
    if (!file) {
        perror("Could not open checksum file");
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "%s ", filename);
    for(int i = 0; i < MD5_DIGEST_LENGTH; i++)
        fprintf(file, "%02x", digest[i]);
    fprintf(file, "\n");
    fclose(file);
}

void check_integrity() {
    FILE *file = fopen(CHECKSUM_FILE, "r");
    if (!file) {
        perror("Could not open checksum file for verification");
        return;
    }
    
    char filename[256];
    unsigned char stored_digest[MD5_DIGEST_LENGTH], current_digest[MD5_DIGEST_LENGTH];
    
    while (fscanf(file, "%s", filename) == 1) {
        for(int i = 0; i < MD5_DIGEST_LENGTH; i++)
            fscanf(file, "%02x", &stored_digest[i]);

        calculate_md5(filename, current_digest);
        
        if(memcmp(stored_digest, current_digest, MD5_DIGEST_LENGTH) != 0) {
            printf("WARNING: The file %s has been modified!\n", filename);
        } else {
            printf("File %s is intact.\n", filename);
        }
    }
    
    fclose(file);
}

void backup_system(char **filenames, int file_count) {
    create_backup_dir();

    for (int i = 0; i < file_count; i++) {
        unsigned char digest[MD5_DIGEST_LENGTH];
        backup_file(filenames[i]);
        calculate_md5(filenames[i], digest);
        write_checksum(filenames[i], digest);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    backup_system(&argv[1], argc - 1);
    check_integrity();
    
    return EXIT_SUCCESS;
}