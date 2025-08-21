//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>

// Define the maximum size of a file path.
#define MAX_PATH_SIZE 256

// Define the number of files to synchronize.
#define NUM_FILES 10

// Define the synchronization interval in seconds.
#define SYNC_INTERVAL 60

// Define the list of files to synchronize.
static char *files[NUM_FILES] = {
    "/tmp/file1.txt",
    "/tmp/file2.txt",
    "/tmp/file3.txt",
    "/tmp/file4.txt",
    "/tmp/file5.txt",
    "/tmp/file6.txt",
    "/tmp/file7.txt",
    "/tmp/file8.txt",
    "/tmp/file9.txt",
    "/tmp/file10.txt",
};

// Declare the main function.
int main(int argc, char *argv[]) {
    // Parse the command-line arguments.
    int opt;
    while ((opt = getopt(argc, argv, "h")) != -1) {
        switch (opt) {
            case 'h':
                printf("Usage: %s [-h]\n", argv[0]);
                printf("Options:\n");
                printf("  -h  Show this help message and exit.\n");
                exit(EXIT_SUCCESS);
            default:
                fprintf(stderr, "Invalid option: %c\n", opt);
                exit(EXIT_FAILURE);
        }
    }

    // Create the synchronization directory if it doesn't exist.
    if (mkdir("/tmp/sync", 0755) < 0 && errno != EEXIST) {
        perror("mkdir");
        exit(EXIT_FAILURE);
    }

    // Open the synchronization directory.
    DIR *syncdir = opendir("/tmp/sync");
    if (syncdir == NULL) {
        perror("opendir");
        exit(EXIT_FAILURE);
    }

    // Synchronize the files.
    while (1) {
        // Loop through the list of files.
        for (int i = 0; i < NUM_FILES; i++) {
            // Get the file's metadata.
            struct stat statbuf;
            if (stat(files[i], &statbuf) < 0) {
                perror("stat");
                continue;
            }

            // Check if the file has changed since the last synchronization.
            char *syncfile = malloc(MAX_PATH_SIZE);
            if (syncfile == NULL) {
                perror("malloc");
                continue;
            }
            sprintf(syncfile, "/tmp/sync/%s", files[i]);

            struct stat syncstatbuf;
            if (stat(syncfile, &syncstatbuf) < 0) {
                // The sync file doesn't exist, so the file must have changed.
                syncstatbuf.st_mtime = 0;
            }

            if (statbuf.st_mtime > syncstatbuf.st_mtime) {
                // The file has changed, so update the sync file.
                int fd = open(syncfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (fd < 0) {
                    perror("open");
                    continue;
                }
                close(fd);

                // Copy the file to the synchronization directory.
                fd = open(files[i], O_RDONLY);
                if (fd < 0) {
                    perror("open");
                    continue;
                }
                int outfd = open(syncfile, O_WRONLY);
                if (outfd < 0) {
                    perror("open");
                    close(fd);
                    continue;
                }
                char buf[4096];
                ssize_t nread;
                while ((nread = read(fd, buf, sizeof(buf))) > 0) {
                    if (write(outfd, buf, nread) != nread) {
                        perror("write");
                        close(fd);
                        close(outfd);
                        continue;
                    }
                }
                if (nread < 0) {
                    perror("read");
                    close(fd);
                    close(outfd);
                    continue;
                }
                close(fd);
                close(outfd);
            }

            free(syncfile);
        }

        // Sleep for the synchronization interval.
        sleep(SYNC_INTERVAL);
    }

    // Close the synchronization directory.
    closedir(syncdir);

    return EXIT_SUCCESS;
}