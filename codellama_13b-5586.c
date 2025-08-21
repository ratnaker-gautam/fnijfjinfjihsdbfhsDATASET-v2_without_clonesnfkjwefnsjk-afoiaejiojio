//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>
#include <unistd.h>

#define MAX_CONNECTIONS 10
#define MAX_BUF_SIZE 1024

struct conn_info {
    struct sockaddr_in addr;
    char buf[MAX_BUF_SIZE];
    int fd;
    int port;
};

void handle_connection(struct conn_info *conn) {
    int n;
    char *buf = conn->buf;
    while ((n = recv(conn->fd, buf, MAX_BUF_SIZE, 0)) > 0) {
        if (strstr(buf, "password") != NULL) {
            // Password detected, close connection and send alert
            close(conn->fd);
            send_alert(conn);
            break;
        }
        // Continue reading from socket
        memset(buf, 0, MAX_BUF_SIZE);
    }
}

void send_alert(struct conn_info *conn) {
    // Send alert to admin
    char *message = "Intrusion detected from ";
    char *ip = inet_ntoa(conn->addr.sin_addr);
    strcat(message, ip);
    strcat(message, "\n");
    send(conn->fd, message, strlen(message), 0);
}

int main(int argc, char *argv[]) {
    struct sockaddr_in addr;
    struct conn_info connections[MAX_CONNECTIONS];
    int server_fd, new_fd;
    socklen_t len;

    // Create server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    // Set server address
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    // Bind server socket to address
    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept incoming connection
        len = sizeof(addr);
        new_fd = accept(server_fd, (struct sockaddr *)&addr, &len);
        if (new_fd < 0) {
            perror("accept");
            exit(1);
        }

        // Create connection info struct
        connections[new_fd].fd = new_fd;
        connections[new_fd].port = ntohs(addr.sin_port);
        memcpy(&connections[new_fd].addr, &addr, sizeof(addr));

        // Handle connection
        handle_connection(&connections[new_fd]);
    }

    return 0;
}