//MISTRAL-7B DATASET v1.0 Category: Client Server Application ; Style: portable
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/un.h>

#define SERVER_SOCK "/tmp/mysock"
#define BUFFER_SIZE 1024

int main() {
    int client_fd, server_fd, len;
    char buffer[BUFFER_SIZE];

    // Server part
    int server_sock = socket(AF_UNIX, SOCK_STREAM, 0);
    unlink(SERVER_SOCK);
    struct sockaddr_un server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, SERVER_SOCK);

    bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_sock, 1);

    printf("Server listening on %s\n", SERVER_SOCK);

    while (1) {
        len = sizeof(struct sockaddr_un);
        client_fd = accept(server_sock, NULL, &len);

        read(client_fd, buffer, BUFFER_SIZE);
        printf("Received message from client: %s\n", buffer);

        memset(buffer, 0, BUFFER_SIZE);
        strcat(buffer, "You said: ");
        strcat(buffer, buffer);

        write(client_fd, buffer, strlen(buffer) + 1);
        close(client_fd);
    }

    close(server_sock);

    // Client part
    client_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sun_family = AF_UNIX;
    strcpy(client_addr.sun_path, SERVER_SOCK);

    connect(client_fd, (struct sockaddr *)&client_addr, sizeof(client_addr));

    printf("Connected to server\n");

    fgets(buffer, BUFFER_SIZE, stdin);
    write(client_fd, buffer, strlen(buffer) + 1);

    len = recv(client_fd, buffer, BUFFER_SIZE, 0);
    printf("Server replied: %s\n", buffer);

    close(client_fd);

    return 0;
}