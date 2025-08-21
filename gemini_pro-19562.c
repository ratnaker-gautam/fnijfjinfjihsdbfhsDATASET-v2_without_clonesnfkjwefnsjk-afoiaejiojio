//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <string.h>
#include <sys/time.h>

// Spam detection function, takes a message as a parameter and returns 1 if it is spam, 0 otherwise
int detect_spam(char *message) {
    // Some basic spam detection logic
    if (strstr(message, "$$$") != NULL) {
        return 1;
    } else if (strstr(message, "!!!") != NULL) {
        return 1;
    } else if (strstr(message, "URGENT") != NULL) {
        return 1;
    } else {
        return 0;
    }
}

// Thread function that listens for incoming messages and checks if they are spam
void *message_listener(void *args) {
    // Get the file descriptor for the message queue
    int fd = *((int *)args);

    // Buffer for incoming messages
    char message[1024];

    while (1) {
        // Read a message from the queue
        int num_bytes = read(fd, message, sizeof(message));

        // Check if the message is spam
        int is_spam = detect_spam(message);

        // Print the message and whether it is spam or not
        printf("Received message: %s\n", message);
        printf("Is spam: %d\n", is_spam);
    }

    return NULL;
}

int main() {
    // Create a message queue
    int fd = mq_open("/spam_detection", O_CREAT | O_RDWR, 0666, NULL);
    if (fd == -1) {
        perror("mq_open");
        exit(1);
    }

    // Create a thread to listen for incoming messages
    pthread_t thread;
    if (pthread_create(&thread, NULL, message_listener, &fd) != 0) {
        perror("pthread_create");
        exit(1);
    }

    // Keep the main thread alive to keep the message queue open
    while (1) {
        sleep(1);
    }

    // Close the message queue
    mq_close(fd);

    return 0;
}