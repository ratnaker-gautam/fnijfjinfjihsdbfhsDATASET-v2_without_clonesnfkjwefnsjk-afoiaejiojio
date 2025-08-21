//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: active
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <pthread.h>
#include <stdbool.h>
#include <signal.h>
#include <time.h>
#include <sys/select.h>

// Global variables
int sockfd;
struct sockaddr_in servaddr;
fd_set readfds;
int maxfd;
bool running = true;

// Function to handle incoming connections
void *handle_connection(void *arg) {
    int connfd = *(int *)arg;
    free(arg);

    // Receive the data from the client
    char buffer[1024];
    int nbytes = recv(connfd, buffer, sizeof(buffer), 0);
    if (nbytes <= 0) {
        perror("recv");
        close(connfd);
        return NULL;
    }

    // Parse the data
    char *command = strtok(buffer, " ");
    char *args = strtok(NULL, " ");

    // Handle the command
    if (strcmp(command, "connect") == 0) {
        // Connect to the specified remote host
        struct sockaddr_in remoteaddr;
        memset(&remoteaddr, 0, sizeof(remoteaddr));
        remoteaddr.sin_family = AF_INET;
        remoteaddr.sin_port = htons(atoi(args));
        inet_pton(AF_INET, "127.0.0.1", &remoteaddr.sin_addr);

        int remotefd = socket(AF_INET, SOCK_STREAM, 0);
        if (remotefd == -1) {
            perror("socket");
            close(connfd);
            return NULL;
        }

        if (connect(remotefd, (struct sockaddr *)&remoteaddr, sizeof(remoteaddr)) == -1) {
            perror("connect");
            close(connfd);
            close(remotefd);
            return NULL;
        }

        // Add the remotefd to the set of file descriptors to watch
        FD_SET(remotefd, &readfds);
        if (remotefd > maxfd) {
            maxfd = remotefd;
        }

        // Send the remotefd to the client
        char response[1024];
        snprintf(response, sizeof(response), "%d", remotefd);
        send(connfd, response, strlen(response), 0);
    } else if (strcmp(command, "close") == 0) {
        // Close the specified file descriptor
        int fd = atoi(args);
        close(fd);

        // Remove the file descriptor from the set of file descriptors to watch
        FD_CLR(fd, &readfds);
    } else {
        // Send an error message to the client
        send(connfd, "Invalid command", 15, 0);
    }

    // Close the connection
    close(connfd);

    return NULL;
}

// Function to handle incoming signals
void handle_signal(int signum) {
    // Stop the main loop
    running = false;
}

int main() {
    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket to non-blocking
    int flags = fcntl(sockfd, F_GETFL, 0);
    if (flags == -1) {
        perror("fcntl");
        close(sockfd);
        return EXIT_FAILURE;
    }

    if (fcntl(sockfd, F_SETFL, flags | O_NONBLOCK) == -1) {
        perror("fcntl");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Initialize the set of file descriptors to watch
    FD_ZERO(&readfds);
    FD_SET(sockfd, &readfds);
    maxfd = sockfd;

    // Register a signal handler for SIGINT (Ctrl+C)
    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Main loop
    while (running) {
        // Wait for activity on one of the file descriptors
        struct timeval timeout;
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;
        int ready = select(maxfd + 1, &readfds, NULL, NULL, &timeout);
        if (ready == -1) {
            perror("select");
            close(sockfd);
            return EXIT_FAILURE;
        } else if (ready == 0) {
            // Timeout
            continue;
        }

        // Handle activity on the socket
        if (FD_ISSET(sockfd, &readfds)) {
            // Accept a new connection
            int *connfd = (int *)malloc(sizeof(int));
            if (connfd == NULL) {
                perror("malloc");
                close(sockfd);
                return EXIT_FAILURE;
            }
            socklen_t addrlen = sizeof(struct sockaddr_in);
            *connfd = accept(sockfd, (struct sockaddr *)connfd, &addrlen);
            if (*connfd == -1) {
                perror("accept");
                free(connfd);
                close(sockfd);
                return EXIT_FAILURE;
            }

            // Create a new thread to handle the connection
            pthread_t thread;
            if (pthread_create(&thread, NULL, handle_connection, connfd) != 0) {
                perror("pthread_create");
                free(connfd);
                close(sockfd);
                return EXIT_FAILURE;
            }
        }

        // Handle activity on the other file descriptors
        for (int fd = 0; fd <= maxfd; fd++) {
            if (FD_ISSET(fd, &readfds) && fd != sockfd) {
                // Receive data from the remote host
                char buffer[1024];
                int nbytes = recv(fd, buffer, sizeof(buffer), 0);
                if (nbytes <= 0) {
                    // The remote host has closed the connection
                    close(fd);
                    FD_CLR(fd, &readfds);
                } else {
                    // Send the data to the client
                    send(sockfd, buffer, nbytes, 0);
                }
            }
        }
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}