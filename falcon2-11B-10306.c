//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BACKLOG 10
#define PORT 8080

void handle_client(int socket) {
    char buffer[1000];
    while (1) {
        if (read(socket, buffer, 1000) < 0) {
            perror("Error reading from client");
            break;
        }
        printf("Received: %s\n", buffer);
        if (strcmp(buffer, "bye") == 0) {
            break;
        }
        write(socket, "ACK", 3);
    }
    close(socket);
}

int main() {
    int server_socket, new_socket, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket failed");
        return 1;
    }

    memset((char *)&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    if (listen(server_socket, BACKLOG) < 0) {
        perror("listen");
        return 1;
    }

    while (1) {
        portno = PORT;
        if ((new_socket = accept(server_socket, (struct sockaddr *)&cli_addr, (socklen_t *)&n)) < 0) {
            perror("accept");
            return 1;
        }
        printf("Got a connection from %s\n", inet_ntoa(cli_addr.sin_addr));
        handle_client(new_socket);
    }
    return 0;
}