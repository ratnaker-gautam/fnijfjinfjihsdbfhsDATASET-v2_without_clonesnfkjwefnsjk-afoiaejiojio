//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        char buffer[1024];
        recv(client_sock, buffer, 1024, 0);

        if (strstr(buffer, "HTTP/1.1 200 OK") == NULL) {
            close(client_sock);
            continue;
        }

        char *url = strtok(buffer, " ");
        char *method = strtok(NULL, " ");
        char *host = strtok(NULL, " ");
        char *request = strtok(NULL, " ");

        if (strcmp(method, "GET") != 0) {
            close(client_sock);
            continue;
        }

        if (strcmp(host, "localhost") != 0) {
            close(client_sock);
            continue;
        }

        if (strcmp(request, "/") != 0) {
            close(client_sock);
            continue;
        }

        close(client_sock);
    }

    close(sock);
    return 0;
}