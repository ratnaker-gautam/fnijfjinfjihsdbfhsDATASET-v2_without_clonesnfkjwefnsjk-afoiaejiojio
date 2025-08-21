//GEMINI-pro DATASET v1.0 Category: System administration ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

int main() {
    // Let's get our hands dirty with some file handling!

    // First, we'll create a brand new file to write our secrets in.
    int fd = open("my_secret_file.txt", O_WRONLY | O_CREAT, 0644);
    if (fd == -1) {
        perror("Oops! Couldn't create the file.");
        return EXIT_FAILURE;
    }

    // Now, let's write a special message to our file.
    const char *message = "Hello from your friendly system administrator!";
    ssize_t bytes_written = write(fd, message, strlen(message));
    if (bytes_written == -1) {
        perror("Hmm, there was a problem writing to the file.");
        return EXIT_FAILURE;
    }

    // Yay! We successfully wrote our message. Now let's close the file.
    close(fd);

    // But wait, there's more! We'll also print the file's contents to the screen.
    fd = open("my_secret_file.txt", O_RDONLY);
    if (fd == -1) {
        perror("Oh dear, couldn't open the file for reading.");
        return EXIT_FAILURE;
    }

    // Let's read the file's contents into a buffer.
    char buffer[1024];
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read == -1) {
        perror("Uh-oh, there was an issue reading from the file.");
        return EXIT_FAILURE;
    }

    // Close the file once we're done with it.
    close(fd);

    // And finally, let's share our file's contents with the world.
    printf("And here's what we found inside the file:\n\n%s", buffer);

    // Mission accomplished! We've become file-handling pros.
    return EXIT_SUCCESS;
}