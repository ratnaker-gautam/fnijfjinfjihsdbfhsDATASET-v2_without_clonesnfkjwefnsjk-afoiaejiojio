//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: surprised
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int server_fd, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(server_addr);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding to socket");
        return 1;
    }

    listen(server_fd, 5);

    if ((new_socket = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen)) == -1) {
        perror("Error accepting connection");
        return 1;
    }

    int buffer_size = 1024;
    char buffer[buffer_size];

    printf("Connected to client: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    while (1) {
        if (read(new_socket, buffer, buffer_size) == -1) {
            perror("Error reading from socket");
            return 1;
        }

        printf("Received: %s\n", buffer);

        if (write(new_socket, "Hello, World!", 13) == -1) {
            perror("Error writing to socket");
            return 1;
        }
    }

    close(new_socket);
    close(server_fd);
    return 0;
}