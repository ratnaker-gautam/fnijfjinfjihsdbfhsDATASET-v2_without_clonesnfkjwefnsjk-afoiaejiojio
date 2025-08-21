//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>

// Signature database
#define MAX_SIGS 1000
char signatures[MAX_SIGS][512];
int num_sigs = 0;

// Scanned file buffer
#define MAX_BUF_SIZE 1024
char buffer[MAX_BUF_SIZE];

// Scan a single file
int scan_file(const char *filename) {
    // Open the file
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return -1;
    }

    // Read the file into the buffer
    int bytes_read = read(fd, buffer, MAX_BUF_SIZE);
    if (bytes_read == -1) {
        perror("read");
        close(fd);
        return -1;
    }
    close(fd);

    // Scan the buffer for signatures
    for (int i = 0; i < num_sigs; i++) {
        if (strstr(buffer, signatures[i]) != NULL) {
            return 1;  // Signature found
        }
    }

    return 0;  // No signature found
}

// Scan a directory
int scan_dir(const char *dirname) {
    // Open the directory
    DIR *dir = opendir(dirname);
    if (dir == NULL) {
        perror("opendir");
        return -1;
    }

    // Iterate over the directory entries
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        // Skip ".", "..", and hidden files
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0 || entry->d_name[0] == '.') {
            continue;
        }

        // Construct the full path to the file
        char path[strlen(dirname) + strlen(entry->d_name) + 2];
        sprintf(path, "%s/%s", dirname, entry->d_name);

        // Get the file type
        struct stat st;
        if (stat(path, &st) == -1) {
            perror("stat");
            continue;
        }

        // If it's a directory, scan it recursively
        if (S_ISDIR(st.st_mode)) {
            scan_dir(path);
            continue;
        }

        // If it's a regular file, scan it
        if (S_ISREG(st.st_mode)) {
            if (scan_file(path) == 1) {
                printf("Virus found in %s\n", path);
            }
        }
    }

    // Close the directory
    closedir(dir);

    return 0;
}

// Initialize the signature database
void init_signatures() {
    // TODO: Hard-coded signatures are just for example purposes. Replace with a dynamic signature loading mechanism.
    strcpy(signatures[0], "41 56 41 50");  // "shellcode"
    strcpy(signatures[1], "31 c0 40 3c 24 04");  // "xorl %eax,%eax; inc %eax; cmp $4,%al"
    strcpy(signatures[2], "31 c9 31 d2 66 b8 6c 01");  // "xorl %ecx,%ecx; xorl %edx,%edx; mov $0x16c,%ax"
    strcpy(signatures[3], "31 c0 50 68 2f 2f 73 68");  // "xorl %eax,%eax; pushl $0x68732f2f; pushl $0x68"
    num_sigs = 4;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    init_signatures();

    if (scan_dir(argv[1]) == -1) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}