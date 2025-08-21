//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: Ada Lovelace
// Ada Lovelace style C chat server
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    // Create a socket
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server
    struct sockaddr_in serveraddr;
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(8080);
    int opt = 1;
    if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int)) == -1) {
        perror("setsockopt error");
        exit(EXIT_FAILURE);
    }
    if (bind(listenfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    if (listen(listenfd, 5) == -1) {
        perror("listen error");
        exit(EXIT_FAILURE);
    }

    // Accept connections and handle them
    while (1) {
        int connfd = accept(listenfd, NULL, NULL);
        if (connfd == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }
        char buffer[1024];
        while (1) {
            int n = read(connfd, buffer, sizeof(buffer));
            if (n < 0) {
                perror("read failed");
                exit(EXIT_FAILURE);
            }
            printf("Received: %s\n", buffer);
            buffer[n] = '\0';
            write(connfd, "Hello, World!", 12);
            if (write(connfd, buffer, n) == -1) {
                perror("write failed");
                exit(EXIT_FAILURE);
            }
            if (strstr(buffer, "bye")!= NULL) {
                break;
            }
        }
        close(connfd);
    }

    close(listenfd);
    return 0;
}