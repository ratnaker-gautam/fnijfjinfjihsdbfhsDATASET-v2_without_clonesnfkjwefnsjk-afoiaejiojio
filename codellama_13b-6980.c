//Code Llama-13B DATASET v1.0 Category: Smart home automation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error opening socket");
        exit(1);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    memset(server_addr.sin_zero, '\0', sizeof server_addr.sin_zero);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof server_addr) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Waiting for connections...\n");

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof client_addr;

        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sock < 0) {
            perror("Error accepting connection");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[1024];
        memset(buffer, '\0', sizeof buffer);

        while (1) {
            int n = recv(client_sock, buffer, sizeof buffer, 0);
            if (n < 0) {
                perror("Error receiving message");
                break;
            }

            printf("Received: %s\n", buffer);

            char* response = "Hello, client!";
            if (send(client_sock, response, strlen(response), 0) < 0) {
                perror("Error sending response");
                break;
            }
        }

        close(client_sock);
    }

    close(sock);
    return 0;
}