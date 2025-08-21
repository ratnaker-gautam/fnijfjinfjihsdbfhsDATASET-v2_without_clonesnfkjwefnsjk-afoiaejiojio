//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <dirent.h>
#include <errno.h>
#include <signal.h>
#include <string.h>

#define BUF_SIZE 4096

// Global variables for signal handling
volatile int sigint_received = 0;
volatile int sighup_received = 0;

// Signal handlers
void sigint_handler(int signo) {
    sigint_received = 1;
}

void sighup_handler(int signo) {
    sighup_received = 1;    
}

int main(int argc, char *argv[]) {
    // Register signal handlers
    signal(SIGINT, sigint_handler);
    signal(SIGHUP, sighup_handler);

    // Parse command line arguments
    char *src_dir = NULL;
    char *dst_dir = NULL;
    int interval = 60; // Default backup interval in seconds
    int verbose = 0; // Default verbosity level

    opterr = 0;
    int c;
    while ((c = getopt(argc, argv, "s:d:i:v")) != -1) {
        switch (c) {
            case 's':
                src_dir = optarg;
                break;
            case 'd':
                dst_dir = optarg;
                break;
            case 'i':
                interval = atoi(optarg);
                break;
            case 'v':
                verbose = 1;
                break;
            case '?':
                if (optopt == 's' || optopt == 'd' || optopt == 'i')
                    fprintf(stderr, "Option -%c requires an argument.\n", optopt);
                else if (isprint(optopt))
                    fprintf(stderr, "Unknown option `-%c'.\n", optopt);
                else
                    fprintf(stderr, "Unknown option character `\\x%x'.\n", optopt);
                return 1;
            default:
                abort();
        }
    }

    // Check if source and destination directories are specified
    if (!src_dir || !dst_dir) {
        fprintf(stderr, "Usage: %s -s source_directory -d destination_directory [-i interval] [-v]\n", argv[0]);
        return 1;
    }

    // Check if the source directory exists
    struct stat st;
    if (stat(src_dir, &st) != 0) {
        fprintf(stderr, "Source directory %s does not exist.\n", src_dir);
        return 1;
    }

    // Check if the destination directory exists
    if (stat(dst_dir, &st) != 0) {
        // Create the destination directory
        if (mkdir(dst_dir, 0755) != 0) {
            fprintf(stderr, "Could not create destination directory %s.\n", dst_dir);
            return 1;
        }
    }

    // Main loop
    while (!sigint_received && !sighup_received) {
        // Get the current time
        time_t t = time(NULL);

        // Create a backup directory with the current timestamp
        char backup_dir[256];
        strftime(backup_dir, 256, "%Y-%m-%d_%H-%M-%S", localtime(&t));
        snprintf(backup_dir, 256, "%s/%s", dst_dir, backup_dir);

        // Create the backup directory
        if (mkdir(backup_dir, 0755) != 0) {
            fprintf(stderr, "Could not create backup directory %s.\n", backup_dir);
            continue;
        }

        // Iterate over the files in the source directory
        DIR *dir = opendir(src_dir);
        if (dir == NULL) {
            fprintf(stderr, "Could not open source directory %s.\n", src_dir);
            continue;
        }

        struct dirent *ent;
        while ((ent = readdir(dir)) != NULL) {
            // Skip . and ..
            if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
                continue;

            // Create the full path to the source file
            char src_file[256];
            snprintf(src_file, 256, "%s/%s", src_dir, ent->d_name);

            // Create the full path to the destination file
            char dst_file[256];
            snprintf(dst_file, 256, "%s/%s", backup_dir, ent->d_name);

            // Copy the file
            int src_fd = open(src_file, O_RDONLY);
            if (src_fd == -1) {
                fprintf(stderr, "Could not open source file %s.\n", src_file);
                continue;
            }

            int dst_fd = open(dst_file, O_WRONLY | O_CREAT, 0644);
            if (dst_fd == -1) {
                fprintf(stderr, "Could not open destination file %s.\n", dst_file);
                close(src_fd);
                continue;
            }

            char buf[BUF_SIZE];
            int n;
            while ((n = read(src_fd, buf, BUF_SIZE)) > 0) {
                if (write(dst_fd, buf, n) != n) {
                    fprintf(stderr, "Could not write to destination file %s.\n", dst_file);
                    break;
                }
            }

            close(src_fd);
            close(dst_fd);

            if (verbose)
                printf("Copied %s to %s.\n", src_file, dst_file);
        }

        closedir(dir);

        // Sleep for the specified interval
        sleep(interval);
    }

    if (verbose)
        printf("Exiting backup system.\n");

    return 0;
}