//GEMINI-pro DATASET v1.0 Category: System administration ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

// Define the maximum size of the buffer
#define BUF_SIZE 1024

// Function to securely read a password from the user
int read_password(char *password, size_t size) {
    // Disable echo on the terminal
    system("stty -echo");

    // Prompt the user to enter their password
    printf("Enter your password: ");

    // Read the password from the user
    fgets(password, size, stdin);

    // Remove the newline character from the password
    password[strcspn(password, "\n")] = '\0';

    // Re-enable echo on the terminal
    system("stty echo");

    return 0;
}

// Function to securely wipe a file
int wipe_file(const char *filename) {
    // Open the file for writing
    int fd = open(filename, O_WRONLY | O_TRUNC);
    if (fd == -1) {
        perror("open");
        return -1;
    }

    // Write random data to the file
    char buf[BUF_SIZE];
    for (int i = 0; i < 10; i++) {
        // Generate a random buffer
        for (int j = 0; j < BUF_SIZE; j++) {
            buf[j] = rand() % 256;
        }

        // Write the random buffer to the file
        if (write(fd, buf, BUF_SIZE) == -1) {
            perror("write");
            close(fd);
            return -1;
        }
    }

    // Close the file
    close(fd);

    return 0;
}

int main() {
    // Declare the variables
    char password[BUF_SIZE];
    char filename[BUF_SIZE];

    // Read the password from the user
    if (read_password(password, BUF_SIZE) == -1) {
        perror("read_password");
        return -1;
    }

    // Prompt the user to enter the filename
    printf("Enter the filename: ");

    // Read the filename from the user
    fgets(filename, BUF_SIZE, stdin);

    // Remove the newline character from the filename
    filename[strcspn(filename, "\n")] = '\0';

    // Wipe the file
    if (wipe_file(filename) == -1) {
        perror("wipe_file");
        return -1;
    }

    // Securely delete the password from memory
    memset(password, 0, strlen(password));

    // Print a success message
    printf("File wiped successfully.\n");

    return 0;
}