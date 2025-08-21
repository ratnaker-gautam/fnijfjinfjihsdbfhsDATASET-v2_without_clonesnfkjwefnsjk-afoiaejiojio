//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_fd, client_fd, port_no;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    listen(server_fd, 5);
    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, (socklen_t*)&port_no);
    if (client_fd < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    while (1) {
        int n = read(client_fd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("Read error");
            exit(EXIT_FAILURE);
        }
        printf("%s", buffer);
        write(client_fd, "Received\n", strlen("Received\n"));
    }

    close(server_fd);
    close(client_fd);

    return 0;
}