//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_CLIENTS 10
#define MAX_REQUEST_SIZE 1024

struct client {
    int fd;
    char request[MAX_REQUEST_SIZE];
    int request_len;
};

struct server {
    int sockfd;
    struct client clients[MAX_CLIENTS];
    int num_clients;
};

int create_server_socket(int port) {
    int sockfd;
    struct sockaddr_in addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    return sockfd;
}

void accept_client(struct server *server) {
    struct sockaddr_in addr;
    socklen_t addr_len;
    int fd;

    addr_len = sizeof(addr);
    fd = accept(server->sockfd, (struct sockaddr *)&addr, &addr_len);
    if (fd < 0) {
        perror("accept");
        return;
    }

    if (server->num_clients >= MAX_CLIENTS) {
        close(fd);
        return;
    }

    server->clients[server->num_clients].fd = fd;
    server->num_clients++;
}

void handle_client(struct server *server, int index) {
    struct client *client = &server->clients[index];
    int bytes_read;

    while (1) {
        bytes_read = read(client->fd, client->request, MAX_REQUEST_SIZE);
        if (bytes_read < 0) {
            perror("read");
            break;
        } else if (bytes_read == 0) {
            break;
        }

        client->request_len = bytes_read;
        process_request(client);
    }

    close(client->fd);
    server->num_clients--;
}

void process_request(struct client *client) {
    char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello, world!";

    write(client->fd, response, strlen(response));
}

int main(int argc, char **argv) {
    struct server server;
    int port;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(1);
    }

    port = atoi(argv[1]);

    server.sockfd = create_server_socket(port);
    if (server.sockfd < 0) {
        exit(1);
    }

    while (1) {
        accept_client(&server);

        for (int i = 0; i < server.num_clients; i++) {
            handle_client(&server, i);
        }
    }

    close(server.sockfd);

    return 0;
}