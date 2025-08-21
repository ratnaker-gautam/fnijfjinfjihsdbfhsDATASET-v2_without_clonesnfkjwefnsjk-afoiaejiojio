//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 1024

/* Function prototypes */
int create_pipe(int *fildes);
int write_to_pipe(int fd, char *buf, int nbytes);
int read_from_pipe(int fd, char *buf, int nbytes);
int close_pipe(int fd);

int main() {
    int fildes[2];
    char buf[MAX_SIZE];
    int nbytes;

    /* Create a pipe */
    if (create_pipe(fildes) == FALSE) {
        printf("Error: Failed to create pipe\n");
        return 1;
    }

    /* Write data to the pipe */
    strcpy(buf, "Hello, world!");
    nbytes = strlen(buf);
    if (write_to_pipe(fildes[1], buf, nbytes) == FALSE) {
        printf("Error: Failed to write to pipe\n");
        return 1;
    }

    /* Read data from the pipe */
    nbytes = 0;
    if (read_from_pipe(fildes[0], buf, MAX_SIZE) == FALSE) {
        printf("Error: Failed to read from pipe\n");
        return 1;
    }

    /* Print the received data */
    printf("Received data: %s\n", buf);

    /* Close the pipe */
    if (close_pipe(fildes[0]) == FALSE || close_pipe(fildes[1]) == FALSE) {
        printf("Error: Failed to close pipe\n");
        return 1;
    }

    return 0;
}

/* Function to create a pipe */
int create_pipe(int *fildes) {
    int fd;

    if (pipe(fildes) == -1) {
        printf("Error: Failed to create pipe\n");
        return FALSE;
    }

    return TRUE;
}

/* Function to write data to the pipe */
int write_to_pipe(int fd, char *buf, int nbytes) {
    int nwritten;

    if (write(fd, buf, nbytes)!= nbytes) {
        printf("Error: Failed to write to pipe\n");
        return FALSE;
    }

    return TRUE;
}

/* Function to read data from the pipe */
int read_from_pipe(int fd, char *buf, int nbytes) {
    int nread;

    if (read(fd, buf, nbytes)!= nbytes) {
        printf("Error: Failed to read from pipe\n");
        return FALSE;
    }

    return TRUE;
}

/* Function to close the pipe */
int close_pipe(int fd) {
    if (close(fd) == -1) {
        printf("Error: Failed to close pipe\n");
        return FALSE;
    }

    return TRUE;
}