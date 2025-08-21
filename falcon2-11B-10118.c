//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_fd, client_fd;
    int yes = 1;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(server_fd, 5);

    client_fd = accept(server_fd, NULL, NULL);

    char buffer[256];
    memset(buffer, 0, sizeof(buffer));

    while (1) {
        ssize_t read_size = recv(client_fd, buffer, sizeof(buffer), 0);

        if (read_size < 0) {
            perror("recv");
            exit(1);
        }

        printf("%s\n", buffer);

        if (strlen(buffer) == 0) {
            break;
        }

        ssize_t write_size = send(client_fd, buffer, strlen(buffer), 0);

        if (write_size < 0) {
            perror("send");
            exit(1);
        }
    }

    close(server_fd);
    close(client_fd);

    return 0;
}