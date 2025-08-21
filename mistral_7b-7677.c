//MISTRAL-7B DATASET v1.0 Category: Firewall ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <time.h>

#define PORT 8080
#define MAX_BUFFER 1024

int main(int argc, char const *argv[]) {
    int server_fd, client_fd, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFFER] = {0};

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }

    printf("Firewall started on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(client_addr);
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
            perror("Accept");
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        int allowed_ports[] = {80, 443, 22};
        int allowed_port_len = sizeof(allowed_ports) / sizeof(allowed_ports[0]);

        int client_port = ntohs(client_addr.sin_port);
        int i;

        for (i = 0; i < allowed_port_len; ++i) {
            if (client_port == allowed_ports[i]) {
                printf("Client on allowed port: %d\n", client_port);
                break;
            }
        }

        if (i == allowed_port_len) {
            printf("Client on unallowed port: %d\n", client_port);
            close(client_fd);
            continue;
        }

        recv(client_fd, buffer, MAX_BUFFER, 0);
        printf("Received data from client: %s\n", buffer);

        char response[MAX_BUFFER] = "You have been blocked by the firewall\n";
        send(client_fd, response, strlen(response), 0);

        close(client_fd);
    }

    return 0;
}