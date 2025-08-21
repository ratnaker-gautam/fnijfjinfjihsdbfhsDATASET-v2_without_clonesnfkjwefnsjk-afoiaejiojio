//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_LEN 256
#define COOKIE_FILE "cookie.txt"

void sanitize_input(char *input) {
    int len = strlen(input);
    int i;
    for (i = 0; i < len; i++) {
        if (input[i] >= 'A' && input[i] <= 'Z') {
            // Uppercase letter, fine
        } else if (input[i] >= 'a' && input[i] <= 'z') {
            // Lowercase letter, fine
        } else if (input[i] >= '0' && input[i] <= '9') {
            // Digit, fine
        } else if (input[i] == '_') {
            // Underscore, fine
        } else if (input[i] == '.' || input[i] == '-' || input[i] == '~') {
            // Dot, hyphen, tilde, fine
        } else {
            // Any other character, replace with an underscore
            input[i] = '_';
        }
    }
}

int main(int argc, char *argv[]) {
    char input[MAX_LEN];
    char cookie[MAX_LEN];
    int fd;

    printf("Welcome, curious cookie thief!\n");
    printf("Please enter the name of the cookie file to steal: ");

    fgets(input, MAX_LEN, stdin); // Get user input
    sanitize_input(input); // Sanitize user input

    strcpy(cookie, COOKIE_FILE);
    strcat(cookie, input); // Concatenate user input to the cookie file name

    fd = open(cookie, O_RDONLY); // Open the cookie file
    if (fd < 0) {
        perror("Error opening cookie file");
        exit(1);
    }

    ssize_t bytes_read = read(fd, cookie, MAX_LEN - 1); // Read cookie contents into cookie array
    if (bytes_read < 0) {
        perror("Error reading cookie file");
        exit(1);
    }

    cookie[bytes_read] = '\0'; // Null terminate the cookie string

    printf("Stolen cookie: %s\n", cookie);

    close(fd); // Close the cookie file

    return 0;
}