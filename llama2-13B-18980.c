//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <dirent.h>

#define MAX_LINE_LEN 1024
#define MAX_PROCESSES 10

struct process {
    int pid;
    char *command;
    char *directory;
    char *filename;
    int status;
};

int main(void) {
    char *directories[MAX_PROCESSES];
    char *command_line[MAX_PROCESSES];
    char *filename_list[MAX_PROCESSES];
    int i;

    // Initialize variables
    for (i = 0; i < MAX_PROCESSES; i++) {
        directories[i] = NULL;
        command_line[i] = NULL;
        filename_list[i] = NULL;
    }

    // Get list of directories
    DIR *dirp;
    struct dirent *dirent;
    dirp = opendir("/path/to/directories");
    if (dirp == NULL) {
        perror("Error opening directory");
        return 1;
    }

    while ((dirent = readdir(dirp)) != NULL) {
        if (strcmp(dirent->d_name, ".") != 0 && strcmp(dirent->d_name, "..") != 0) {
            directories[i] = dirent->d_name;
            i++;
            if (i >= MAX_PROCESSES) {
                break;
            }
        }
    }

    // Get list of files in each directory
    for (i = 0; i < MAX_PROCESSES; i++) {
        if (directories[i] != NULL) {
            command_line[i] = malloc(sizeof("ls -l") + strlen(directories[i]));
            sprintf(command_line[i], "ls -l %s", directories[i]);
            filename_list[i] = malloc(sizeof("ls -l") + strlen(directories[i]));
            sprintf(filename_list[i], "ls -l %s", directories[i]);
            system(command_line[i]);
            wait(NULL);
        }
    }

    // Check if any processes failed
    for (i = 0; i < MAX_PROCESSES; i++) {
        if (filename_list[i] == NULL) {
            continue;
        }
        if (strstr(filename_list[i], "error") != NULL) {
            fprintf(stderr, "Error: %s\n", filename_list[i]);
        }
    }

    return 0;
}