//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CONNECTIONS 10
#define MAX_BUFFER_SIZE 1024

struct connection {
    int sockfd;
    struct sockaddr_in addr;
    char buffer[MAX_BUFFER_SIZE];
    int buffer_len;
};

struct firewall {
    int listenfd;
    struct sockaddr_in listenaddr;
    struct connection connections[MAX_CONNECTIONS];
    int num_connections;
};

int firewall_init(struct firewall *fw, int port) {
    int sockfd;
    struct sockaddr_in addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &addr, sizeof(addr)) == -1) {
        perror("bind");
        close(sockfd);
        return -1;
    }

    if (listen(sockfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        close(sockfd);
        return -1;
    }

    fw->listenfd = sockfd;
    fw->listenaddr = addr;
    fw->num_connections = 0;

    return 0;
}

int firewall_accept(struct firewall *fw) {
    int sockfd;
    struct sockaddr_in addr;
    socklen_t addrlen;

    addrlen = sizeof(addr);
    sockfd = accept(fw->listenfd, (struct sockaddr *) &addr, &addrlen);
    if (sockfd == -1) {
        perror("accept");
        return -1;
    }

    if (fw->num_connections == MAX_CONNECTIONS) {
        close(sockfd);
        return -1;
    }

    fw->connections[fw->num_connections].sockfd = sockfd;
    fw->connections[fw->num_connections].addr = addr;
    fw->connections[fw->num_connections].buffer_len = 0;
    fw->num_connections++;

    return 0;
}

int firewall_recv(struct firewall *fw, int conn_idx) {
    struct connection *conn = &fw->connections[conn_idx];
    int nbytes;

    nbytes = recv(conn->sockfd, conn->buffer, MAX_BUFFER_SIZE, 0);
    if (nbytes == -1) {
        perror("recv");
        return -1;
    } else if (nbytes == 0) {
        return 0;
    }

    conn->buffer_len = nbytes;

    return nbytes;
}

int firewall_send(struct firewall *fw, int conn_idx, char *buffer, int buffer_len) {
    struct connection *conn = &fw->connections[conn_idx];
    int nbytes;

    nbytes = send(conn->sockfd, buffer, buffer_len, 0);
    if (nbytes == -1) {
        perror("send");
        return -1;
    }

    return nbytes;
}

int firewall_close(struct firewall *fw, int conn_idx) {
    struct connection *conn = &fw->connections[conn_idx];

    close(conn->sockfd);

    if (conn_idx < fw->num_connections - 1) {
        fw->connections[conn_idx] = fw->connections[fw->num_connections - 1];
    }
    fw->num_connections--;

    return 0;
}

int main(int argc, char **argv) {
    struct firewall fw;
    int listen_port;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <listen_port>\n", argv[0]);
        return -1;
    }

    listen_port = atoi(argv[1]);

    if (firewall_init(&fw, listen_port) == -1) {
        fprintf(stderr, "Error initializing firewall\n");
        return -1;
    }

    while (1) {
        int i;

        if (firewall_accept(&fw) == -1) {
            fprintf(stderr, "Error accepting connection\n");
            continue;
        }

        for (i = 0; i < fw.num_connections; i++) {
            int nbytes;

            nbytes = firewall_recv(&fw, i);
            if (nbytes == -1) {
                fprintf(stderr, "Error receiving data from connection %d\n", i);
                firewall_close(&fw, i);
                continue;
            } else if (nbytes == 0) {
                fprintf(stderr, "Connection %d closed\n", i);
                firewall_close(&fw, i);
                continue;
            }

            // Process the data here...

            firewall_send(&fw, i, "Hello world!", 12);
        }
    }

    return 0;
}