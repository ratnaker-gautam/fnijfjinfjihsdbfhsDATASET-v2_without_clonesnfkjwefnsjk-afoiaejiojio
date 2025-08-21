//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: active
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <poll.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT 8080
#define BUFSIZE 1024

static volatile int keepRunning = 1;

void signalHandler(int signum) {
    keepRunning = 0;
}

int main(int argc, char **argv) {
    int sockfd, newsockfd, ret;
    struct sockaddr_in addr, cliaddr;
    socklen_t cliaddrlen;
    char buf[BUFSIZE];
    struct pollfd fds[2];
    nfds_t nfds = 0;

    // Register signal handler for SIGINT (Ctrl+C)
    signal(SIGINT, signalHandler);

    // Create socket and set it to non-blocking mode
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }
    ret = fcntl(sockfd, F_SETFL, O_NONBLOCK);
    if (ret < 0) {
        perror("fcntl");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Bind socket to port
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    ret = bind(sockfd, (struct sockaddr *) &addr, sizeof(addr));
    if (ret < 0) {
        perror("bind");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    ret = listen(sockfd, 5);
    if (ret < 0) {
        perror("listen");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Configure poll fds
    fds[nfds].fd = sockfd;
    fds[nfds].events = POLLIN;
    nfds++;

    // Main loop
    while (keepRunning) {
        // Poll for events
        ret = poll(fds, nfds, -1);
        if (ret < 0) {
            if (errno == EINTR) {
                continue;
            } else {
                perror("poll");
                close(sockfd);
                return EXIT_FAILURE;
            }
        } else if (ret == 0) {
            continue;
        }

        // Handle events
        for (int i = 0; i < nfds; i++) {
            if (fds[i].revents & POLLIN) {
                // Accept new connection
                if (fds[i].fd == sockfd) {
                    cliaddrlen = sizeof(cliaddr);
                    newsockfd = accept(sockfd, (struct sockaddr *) &cliaddr, &cliaddrlen);
                    if (newsockfd < 0) {
                        if (errno == EAGAIN || errno == EWOULDBLOCK) {
                            // No error, just no new connections
                            continue;
                        } else {
                            perror("accept");
                            close(sockfd);
                            return EXIT_FAILURE;
                        }
                    }
                    nfds++;
                } else {
                    // Read data from client
                    ret = read(fds[i].fd, buf, BUFSIZE);
                    if (ret < 0) {
                        if (errno == EAGAIN || errno == EWOULDBLOCK) {
                            // No error, just no data to read
                            continue;
                        } else {
                            perror("read");
                            close(sockfd);
                            close(newsockfd);
                            return EXIT_FAILURE;
                        }
                    } else if (ret == 0) {
                        // Client closed connection
                        close(fds[i].fd);
                        nfds--;
                    } else {
                        // Process data from client
                        printf("Received data from client: %s\n", buf);
                    }
                }
            }
        }
    }

    // Close sockets
    close(sockfd);
    for (int i = 1; i < nfds; i++) {
        close(fds[i].fd);
    }

    return EXIT_SUCCESS;
}