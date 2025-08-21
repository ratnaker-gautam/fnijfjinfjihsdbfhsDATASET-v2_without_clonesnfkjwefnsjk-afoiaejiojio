//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 10

struct connection {
    int sockfd;
    struct sockaddr_in addr;
};

struct connection connections[MAX_CONNECTIONS];
int num_connections = 0;

void add_connection(int sockfd, struct sockaddr_in addr) {
    connections[num_connections].sockfd = sockfd;
    connections[num_connections].addr = addr;
    num_connections++;
}

void remove_connection(int sockfd) {
    int i;
    for (i = 0; i < num_connections; i++) {
        if (connections[i].sockfd == sockfd) {
            connections[i] = connections[num_connections - 1];
            num_connections--;
            break;
        }
    }
}

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(5555);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    if (listen(listenfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    while (1) {
        clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        add_connection(connfd, cliaddr);

        // Handle the connection in a separate thread
        // ...

        // Close the connection when done
        close(connfd);
        remove_connection(connfd);
    }

    close(listenfd);
    return EXIT_SUCCESS;
}