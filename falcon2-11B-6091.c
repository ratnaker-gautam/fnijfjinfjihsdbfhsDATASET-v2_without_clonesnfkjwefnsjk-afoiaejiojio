//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int server_fd, client_fd, rc;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;

    printf("Simple HTTP Proxy\n");

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    rc = bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (rc == -1) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    rc = listen(server_fd, 5);
    if (rc == -1) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
    if (client_fd == -1) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to client\n");

    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        rc = recv(client_fd, buffer, sizeof(buffer), 0);
        if (rc == -1) {
            perror("Receive failed");
            exit(EXIT_FAILURE);
        }

        printf("Received from client: %s\n", buffer);

        char *url = strstr(buffer, "GET ");
        if (url!= NULL) {
            url += 5;

            char hostname[1024];
            memset(hostname, 0, sizeof(hostname));
            memcpy(hostname, url, strlen(url));
            url += strlen(url);

            struct hostent *host = gethostbyname(hostname);
            if (host == NULL) {
                perror("gethostbyname failed");
                exit(EXIT_FAILURE);
            }

            struct sockaddr_in server_addr;
            memset(&server_addr, 0, sizeof(server_addr));
            server_addr.sin_family = AF_INET;
            memcpy(&server_addr.sin_addr.s_addr, host->h_addr, host->h_length);
            server_addr.sin_port = htons(80);

            int server_fd = socket(AF_INET, SOCK_STREAM, 0);
            if (server_fd == -1) {
                perror("Socket creation failed");
                exit(EXIT_FAILURE);
            }

            rc = connect(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
            if (rc == -1) {
                perror("Connection failed");
                exit(EXIT_FAILURE);
            }

            rc = send(server_fd, url, strlen(url), 0);
            if (rc == -1) {
                perror("Send failed");
                exit(EXIT_FAILURE);
            }

            rc = send(server_fd, buffer, rc, 0);
            if (rc == -1) {
                perror("Send failed");
                exit(EXIT_FAILURE);
            }

            close(server_fd);
        }
    }

    close(client_fd);
    close(server_fd);
    return 0;
}