//Falcon-180B DATASET v1.0 Category: Firewall ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <errno.h>

#define PORT 80
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_sock, conn_sock;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];

    // Create socket
    if ((listen_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen on socket
    if (listen(listen_sock, BACKLOG) == -1) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept connection
        if ((conn_sock = accept(listen_sock, (struct sockaddr *)&client_addr, sizeof(client_addr))) == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Set timeout
        struct timeval timeout;
        timeout.tv_sec = 10;
        timeout.tv_usec = 0;
        setsockopt(conn_sock, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
        setsockopt(conn_sock, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

        // Receive request
        int bytes_received = 0;
        while ((bytes_received = recv(conn_sock, buffer, BUF_SIZE, 0)) > 0) {
            // Process request
            char *request_start = strstr(buffer, "GET ");
            if (request_start!= NULL) {
                char *request_end = strstr(request_start, " HTTP/");
                if (request_end!= NULL) {
                    *request_end = '\0';
                    printf("Request: %s\n", request_start);

                    // Send response
                    char response[BUF_SIZE];
                    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
                    send(conn_sock, response, strlen(response), 0);
                }
            }

            // Clear buffer
            memset(buffer, 0, BUF_SIZE);
        }

        // Close connection
        close(conn_sock);
    }

    return 0;
}