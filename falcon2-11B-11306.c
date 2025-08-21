//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: visionary
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int server_fd, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(1);
    }

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8888);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &addrlen)) < 0) {
            perror("accept");
            exit(1);
        }

        char buffer[1024];
        int n;

        while ((n = recv(new_socket, buffer, sizeof(buffer), 0)) > 0) {
            if (strstr(buffer, "firewall")!= NULL) {
                close(new_socket);
                printf("Firewall rule added: %s\n", buffer);
            } else {
                send(new_socket, "Invalid request", 14, 0);
            }
        }

        close(new_socket);
    }

    close(server_fd);
    return 0;
}