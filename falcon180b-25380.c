//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUFFERSIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {

    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFERSIZE];
    int addrlen = sizeof(cli_addr);

    // create socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == 0) {
        printf("socket failed");
        exit(1);
    }

    // set socket options
    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // fill server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // bind
    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed");
        exit(1);
    }

    // listen
    if (listen(listen_fd, BACKLOG) < 0) {
        printf("listen failed");
        exit(1);
    }

    printf("Server is running on port %d\n", PORT);

    while (TRUE) {
        // accept connection
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &addrlen);
        if (conn_fd < 0) {
            printf("accept failed");
            exit(1);
        }

        printf("Connection accepted\n");

        // send welcome message
        send(conn_fd, "Welcome to the server!\r\n", strlen("Welcome to the server!\r\n"), 0);

        // receive request
        memset(buffer, 0, BUFFERSIZE);
        if (recv(conn_fd, buffer, BUFFERSIZE, 0) <= 0) {
            printf("recv failed");
            exit(1);
        }

        printf("Request received: %s", buffer);

        // send response
        strcat(buffer, "Response from server\r\n");
        send(conn_fd, buffer, strlen(buffer), 0);

        // close connection
        close(conn_fd);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}