//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char const *argv[])
{
    int sock = 0, new_sock = 0;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char *hello = "Welcome to the chat application!";

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d\n", PORT);

    while (1) {
        if ((new_sock = accept(sock, (struct sockaddr *)&address,
                               (socklen_t *)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection, IP: %s, Port: %d\n",
               inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        send(new_sock, hello, strlen(hello), 0);

        while (1) {
            ssize_t read_size;

            read_size = recv(new_sock, buffer, BUFFER_SIZE, 0);
            if (read_size <= 0) {
                if (read_size == 0) {
                    printf("Client disconnected\n");
                } else if (read_size < 0) {
                    perror("recv failed");
                }
                break;
            }

            printf("Client: %s", buffer);
            fflush(stdout);

            fgets(buffer, BUFFER_SIZE, stdin);

            send(new_sock, buffer, strlen(buffer), 0);
        }

        close(new_sock);
    }

    close(sock);

    return 0;
}