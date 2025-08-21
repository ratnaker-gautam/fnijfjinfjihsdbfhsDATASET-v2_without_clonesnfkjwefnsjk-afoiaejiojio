//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Let's get our hands dirty with some definitions
#define BUFSIZE 1024
#define MAX_CONNECTIONS 100

// The heart of our IDS, our trusty firewall
int firewall(int port) {
    // Setting up our listening socket
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        exit(1);
    }

    // Binding our socket to the specified port
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(port);

    if (bind(listenfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind");
        close(listenfd);
        exit(1);
    }

    // Listening mode activated!
    if (listen(listenfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        close(listenfd);
        exit(1);
    }

    // Time to welcome our guests
    int maxfd = listenfd;
    fd_set readfds;
    while (1) {
        FD_ZERO(&readfds);
        FD_SET(listenfd, &readfds);

        // Checking for active connections
        for (int i = 0; i < maxfd; i++) {
            if (i != listenfd) {
                FD_SET(i, &readfds);
            }
        }

        // Our trusty select() call, the gatekeeper of connections
        if (select(maxfd + 1, &readfds, NULL, NULL, NULL) == -1) {
            perror("select");
            close(listenfd);
            exit(1);
        }

        // A new connection request? Let's greet them!
        if (FD_ISSET(listenfd, &readfds)) {
            struct sockaddr_in client_addr;
            socklen_t client_len = sizeof(client_addr);
            int connfd = accept(listenfd, (struct sockaddr *)&client_addr, &client_len);
            if (connfd == -1) {
                perror("accept");
                close(listenfd);
                exit(1);
            }

            // Keeping track of the highest file descriptor
            if (connfd > maxfd) {
                maxfd = connfd;
            }
            printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        } else {
            // Handling data from existing connections
            char buf[BUFSIZE];
            for (int i = 0; i < maxfd; i++) {
                if (FD_ISSET(i, &readfds)) {
                    // Receiving data from the client
                    int n = read(i, buf, BUFSIZE);
                    if (n == 0) {
                        // Client gracefully closed the connection
                        close(i);
                        printf("Connection closed by client\n");
                    } else if (n == -1) {
                        // An error occurred during the read
                        perror("read");
                        close(i);
                        close(listenfd);
                        exit(1);
                    } else {
                        // We got some data! Let's analyze it
                        buf[n] = '\0';
                        printf("Received: %s\n", buf);

                        // Our brilliant intrusion detection logic goes here...
                        if (strstr(buf, "attack") || strstr(buf, "hack")) {
                            // Red alert! We've got an intruder!
                            printf("INTRUSION DETECTED! Closing connection\n");
                            close(i);
                        }
                    }
                }
            }
        }
    }

    // Closing all connections and the listening socket
    for (int i = 0; i < maxfd; i++) {
        if (i != listenfd) {
            close(i);
        }
    }
    close(listenfd);

    return 0;
}

// Our main function, where it all begins
int main(int argc, char **argv) {
    // Checking if the user specified a port
    if (argc < 2) {
        printf("Usage: %s <port>\n", argv[0]);
        exit(1);
    }

    // Let's activate our firewall on the specified port
    int port = atoi(argv[1]);
    firewall(port);

    return 0;
}