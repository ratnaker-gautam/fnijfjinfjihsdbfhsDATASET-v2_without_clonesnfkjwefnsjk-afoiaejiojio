//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>
#include <netinet/tcp.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int server_fd, client_fd, addrlen;
    struct sockaddr_in server_addr, client_addr;

    if (argc!= 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &(server_addr.sin_addr));

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        return 1;
    }

    listen(server_fd, 5);
    addrlen = sizeof(client_addr);

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (client_fd == -1) {
            perror("Error accepting connection");
            return 1;
        }

        char buf[1024];
        int n = recv(client_fd, buf, sizeof(buf), 0);
        if (n == -1) {
            perror("Error receiving data");
            return 1;
        }

        if (n < sizeof("GET / HTTP/1.1\r\nHost: example.com\r\n\r\n") - 1) {
            printf("Client request too short\n");
            close(client_fd);
            continue;
        }

        if (strcmp(buf, "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n") == 0) {
            printf("Client connected\n");
            char resp[1024];
            sprintf(resp, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><head><title>Welcome to my website!</title></head><body><h1>Welcome to my website!</h1></body></html>");
            send(client_fd, resp, strlen(resp), 0);
            close(client_fd);
        } else {
            printf("Client request rejected\n");
            close(client_fd);
        }
    }

    return 0;
}