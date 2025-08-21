//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>

#define FIFO_NAME "love_pipe"
#define BUFFER_SIZE 256

void alice() {
    int fd;
    char message[BUFFER_SIZE];

    // Creating the FIFO
    mkfifo(FIFO_NAME, 0666);

    // Messages from Alice
    const char *messages[] = {
        "Oh Bob, every moment without you feels like an eternity!",
        "You are the sun in my sky, the moon in my nights.",
        "Will you meet me under the stars tonight?",
        "My heart beats for you, forever and always!",
        "Your laughter is the sweetest melody in my life."
    };

    for (int i = 0; i < 5; i++) {
        fd = open(FIFO_NAME, O_WRONLY);
        strcpy(message, messages[i]);
        write(fd, message, strlen(message) + 1);
        close(fd);
        sleep(1);
    }

    // Signal end of communication
    strcpy(message, "End");
    fd = open(FIFO_NAME, O_WRONLY);
    write(fd, message, strlen(message) + 1);
    close(fd);
}

void bob() {
    int fd;
    char message[BUFFER_SIZE];

    while (1) {
        fd = open(FIFO_NAME, O_RDONLY);
        read(fd, message, BUFFER_SIZE);
        close(fd);

        if (strcmp(message, "End") == 0) {
            printf("Bob: Our love story shall never end.\n");
            break;
        }

        printf("Bob: %s\n", message);
        sleep(1);
    }
}

int main() {
    if (fork() == 0) {
        alice(); // Child process for Alice
    } else {
        bob();   // Parent process for Bob
    }

    // Clean up the FIFO
    unlink(FIFO_NAME);
    return 0;
}