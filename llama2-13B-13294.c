//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        char buffer[BUFFER_SIZE];
        int bytes_read = read(client_sock, buffer, BUFFER_SIZE);
        if (bytes_read < 0) {
            perror("Read failed");
            exit(EXIT_FAILURE);
        }

        char *request = buffer;
        char *method = strtok(request, " ");
        char *uri = strtok(NULL, " ");
        char *version = strtok(NULL, " ");

        if (strcmp(method, "GET") == 0) {
            char *params = strtok(NULL, " ");
            char *query = "";

            if (params != NULL) {
                query = params;
            }

            char *message = "Hello, world!";
            send(client_sock, message, strlen(message), 0);
        } else if (strcmp(method, "POST") == 0) {
            char *params = strtok(request, " ");
            char *message = "";

            if (params != NULL) {
                message = params;
            }

            send(client_sock, message, strlen(message), 0);
        } else {
            fprintf(stderr, "Unsupported method: %s\n", method);
            exit(EXIT_FAILURE);
        }

        close(client_sock);
    }

    close(sock);

    return 0;
}