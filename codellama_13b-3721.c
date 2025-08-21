//Code Llama-13B DATASET v1.0 Category: System administration ; Style: portable
/*
 * Example C System Administration Program
 *
 * This program demonstrates how to perform system administration tasks
 * in a portable way using the POSIX APIs.
 */

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 1024

int main(void) {
    /* Get the current working directory */
    char cwd[BUF_SIZE];
    getcwd(cwd, BUF_SIZE);
    printf("Current working directory: %s\n", cwd);

    /* Create a new directory */
    char *new_dir = "new_dir";
    if (mkdir(new_dir, 0755) != 0) {
        perror("mkdir failed");
        return 1;
    }

    /* Change the current working directory */
    if (chdir(new_dir) != 0) {
        perror("chdir failed");
        return 1;
    }

    /* Create a new file */
    int fd = open("new_file", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open failed");
        return 1;
    }

    /* Write some data to the file */
    char *data = "This is a new file\n";
    if (write(fd, data, strlen(data)) != strlen(data)) {
        perror("write failed");
        return 1;
    }

    /* Close the file */
    if (close(fd) != 0) {
        perror("close failed");
        return 1;
    }

    /* Delete the new directory and file */
    if (rmdir(new_dir) != 0) {
        perror("rmdir failed");
        return 1;
    }

    /* Change the current working directory back to the original */
    if (chdir(cwd) != 0) {
        perror("chdir failed");
        return 1;
    }

    return 0;
}