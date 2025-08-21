//GEMINI-pro DATASET v1.0 Category: System administration ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <errno.h>
#include <string.h>

// Function to print the usage of the program
void print_usage()
{
    printf("Usage: sysadmin [-h] [-v] [-d] [-f] [-l] [-r] <dir>\n");
    printf("Options:\n");
    printf("  -h: Print this help message\n");
    printf("  -v: Verbose mode\n");
    printf("  -d: Delete the directory\n");
    printf("  -f: Force delete the directory\n");
    printf("  -l: List the contents of the directory\n");
    printf("  -r: Recursively delete the directory\n");
    printf("<dir>: The directory to operate on\n");
}

// Function to delete a directory
int delete_directory(char *dir, int force)
{
    DIR *dp;
    struct dirent *entry;
    int status = 0;

    // Open the directory
    dp = opendir(dir);
    if (dp == NULL) {
        perror("opendir");
        return -1;
    }

    // Read the directory entries
    while ((entry = readdir(dp)) != NULL) {
        // Skip the current and parent directories
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        // Delete the entry
        char path[strlen(dir) + strlen(entry->d_name) + 2];
        sprintf(path, "%s/%s", dir, entry->d_name);
        if (entry->d_type == DT_DIR) {
            // Recursively delete the directory
            status = delete_directory(path, force);
            if (status != 0)
                break;
        } else {
            // Delete the file
            if (unlink(path) != 0) {
                perror("unlink");
                status = -1;
                break;
            }
        }
    }

    // Close the directory
    closedir(dp);

    // Delete the directory itself
    if (status == 0 && rmdir(dir) != 0) {
        if (force) {
            // Force delete the directory
            if (rmdir(dir) != 0) {
                perror("rmdir");
                status = -1;
            }
        } else {
            perror("rmdir");
            status = -1;
        }
    }

    return status;
}

// Main function
int main(int argc, char *argv[])
{
    char *dir;
    int delete = 0;
    int force = 0;
    int list = 0;
    int recursive = 0;
    int verbose = 0;

    // Parse the command-line arguments
    int c;
    while ((c = getopt(argc, argv, "hvdlfcr")) != -1) {
        switch (c) {
            case 'h':
                print_usage();
                return 0;
            case 'v':
                verbose = 1;
                break;
            case 'd':
                delete = 1;
                break;
            case 'f':
                force = 1;
                break;
            case 'l':
                list = 1;
                break;
            case 'r':
                recursive = 1;
                break;
            default:
                print_usage();
                return 1;
        }
    }

    // Check if a directory was specified
    if (optind >= argc) {
        printf("Error: No directory specified\n");
        print_usage();
        return 1;
    }
    dir = argv[optind];

    // Check if the directory exists
    struct stat st;
    if (stat(dir, &st) != 0) {
        perror("stat");
        return 1;
    }

    // Check if the directory is a directory
    if (!S_ISDIR(st.st_mode)) {
        printf("Error: '%s' is not a directory\n", dir);
        return 1;
    }

    // List the contents of the directory
    if (list) {
        DIR *dp;
        struct dirent *entry;
        dp = opendir(dir);
        if (dp == NULL) {
            perror("opendir");
            return 1;
        }
        while ((entry = readdir(dp)) != NULL) {
            // Skip the current and parent directories
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
                continue;
            printf("%s\n", entry->d_name);
        }
        closedir(dp);
        return 0;
    }

    // Delete the directory
    if (delete) {
        if (recursive) {
            // Recursively delete the directory
            if (delete_directory(dir, force) != 0) {
                printf("Error: Could not delete directory '%s'\n", dir);
                return 1;
            }
        } else {
            // Delete the directory itself
            if (rmdir(dir) != 0) {
                if (force) {
                    // Force delete the directory
                    if (rmdir(dir) != 0) {
                        printf("Error: Could not delete directory '%s'\n", dir);
                        return 1;
                    }
                } else {
                    printf("Error: Could not delete directory '%s'\n", dir);
                    return 1;
                }
            }
        }
        if (verbose)
            printf("Deleted directory '%s'\n", dir);
        return 0;
    }

    // Print a help message
    print_usage();
    return 1;
}