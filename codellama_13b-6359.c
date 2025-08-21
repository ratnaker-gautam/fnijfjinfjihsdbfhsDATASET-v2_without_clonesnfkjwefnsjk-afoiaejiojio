//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: portable
/*
 * A unique C Metadata Extractor example program in a portable style
 *
 * This program demonstrates how to extract metadata from a file in a
 * portable way, using the C standard library.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

/* Structure to hold file metadata */
struct file_metadata {
    char *filename;
    int file_size;
    char *file_type;
    char *file_modified;
};

/* Function to extract file metadata */
void extract_metadata(char *filename, struct file_metadata *metadata) {
    /* Get file information */
    struct stat file_info;
    if (stat(filename, &file_info) == -1) {
        perror("stat");
        exit(1);
    }

    /* Get file size */
    metadata->file_size = file_info.st_size;

    /* Get file type */
    metadata->file_type = "file";
    if (S_ISDIR(file_info.st_mode)) {
        metadata->file_type = "directory";
    } else if (S_ISLNK(file_info.st_mode)) {
        metadata->file_type = "symbolic link";
    } else if (S_ISFIFO(file_info.st_mode)) {
        metadata->file_type = "fifo";
    } else if (S_ISBLK(file_info.st_mode)) {
        metadata->file_type = "block device";
    } else if (S_ISCHR(file_info.st_mode)) {
        metadata->file_type = "character device";
    } else if (S_ISSOCK(file_info.st_mode)) {
        metadata->file_type = "socket";
    }

    /* Get file modified time */
    struct tm *file_modified = localtime(&file_info.st_mtime);
    char file_modified_str[20];
    strftime(file_modified_str, sizeof(file_modified_str), "%c", file_modified);
    metadata->file_modified = file_modified_str;
}

/* Main function */
int main(int argc, char *argv[]) {
    /* Check command line arguments */
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    /* Extract file metadata */
    struct file_metadata metadata;
    extract_metadata(argv[1], &metadata);

    /* Print file metadata */
    printf("File name: %s\n", metadata.filename);
    printf("File size: %d bytes\n", metadata.file_size);
    printf("File type: %s\n", metadata.file_type);
    printf("File modified: %s\n", metadata.file_modified);

    return 0;
}