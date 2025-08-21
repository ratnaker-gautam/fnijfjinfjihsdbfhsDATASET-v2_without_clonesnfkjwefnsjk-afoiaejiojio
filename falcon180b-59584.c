//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

typedef struct {
    int fd;
    char buffer[BUFFER_SIZE];
    int buffer_index;
} MessageQueue;

void init_message_queue(MessageQueue *mq) {
    mq->fd = -1;
    mq->buffer_index = 0;
}

int create_message_queue(const char *path) {
    int fd = open(path, O_RDWR | O_CREAT, 0666);
    if (fd == -1) {
        perror("open");
        return -1;
    }
    return fd;
}

int open_message_queue(const char *path) {
    int fd = open(path, O_RDWR);
    if (fd == -1) {
        perror("open");
        return -1;
    }
    return fd;
}

void close_message_queue(int fd) {
    close(fd);
}

int send_message(int fd, const char *message) {
    MessageQueue mq;
    init_message_queue(&mq);
    strcpy(mq.buffer, message);
    write(fd, mq.buffer, strlen(message) + 1);
    return 0;
}

char *receive_message(int fd) {
    MessageQueue mq;
    init_message_queue(&mq);
    read(fd, mq.buffer, BUFFER_SIZE - 1);
    mq.buffer[mq.buffer_index] = '\0';
    return mq.buffer;
}

int main() {
    int server_fd, client_fd;
    pid_t child_pid;

    server_fd = create_message_queue("server_queue");
    if (server_fd == -1) {
        return 1;
    }

    child_pid = fork();
    if (child_pid == 0) {
        // Child process
        close(server_fd);
        server_fd = open_message_queue("server_queue");
        if (server_fd == -1) {
            perror("open");
            return 1;
        }

        while (1) {
            char *message = receive_message(server_fd);
            printf("Received message: %s\n", message);
        }

        close(server_fd);
        return 0;
    } else if (child_pid > 0) {
        // Parent process
        close(server_fd);

        while (1) {
            sleep(1);
            send_message(server_fd, "Hello from parent process!");
        }

        return 0;
    } else {
        // Error forking
        perror("fork");
        return 1;
    }
}