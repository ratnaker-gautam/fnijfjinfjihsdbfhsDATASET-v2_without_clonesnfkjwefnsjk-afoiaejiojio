//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>

void printFileMetadata(const char *filename) {
    struct stat fileStat;

    // Attempt to get the file status
    if (stat(filename, &fileStat) < 0) {
        perror("Error retrieving file metadata");
        return;
    }

    // Print file size
    printf("Gratitude for the file: %s\n", filename);
    printf("---------------------------------\n");

    printf("Size: %lld bytes\n", (long long)fileStat.st_size);

    // Conversion and displaying of creation (birth) time
    printf("Creation Time: %s", ctime(&fileStat.st_ctime));

    // Conversion and displaying of last access time
    printf("Last Access Time: %s", ctime(&fileStat.st_atime));

    // Conversion and displaying of last modification time
    printf("Last Modification Time: %s", ctime(&fileStat.st_mtime));

    // Displaying permissions
    printf("File Permissions: ");
    printf((fileStat.st_mode & S_IRUSR) ? "r" : "-");
    printf((fileStat.st_mode & S_IWUSR) ? "w" : "-");
    printf((fileStat.st_mode & S_IXUSR) ? "x" : "-");
    printf((fileStat.st_mode & S_IRGRP) ? "r" : "-");
    printf((fileStat.st_mode & S_IWGRP) ? "w" : "-");
    printf((fileStat.st_mode & S_IXGRP) ? "x" : "-");
    printf((fileStat.st_mode & S_IROTH) ? "r" : "-");
    printf((fileStat.st_mode & S_IWOTH) ? "w" : "-");
    printf((fileStat.st_mode & S_IXOTH) ? "x" : "-");
    printf("\n");

    printf("---------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    
    printFileMetadata(filename);

    return EXIT_SUCCESS;
}