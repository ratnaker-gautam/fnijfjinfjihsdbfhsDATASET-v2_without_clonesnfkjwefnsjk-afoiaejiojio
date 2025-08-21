//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: sophisticated
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(char *message) {
    fputs(message, stderr);
    fputs("\n", stderr);
    exit(1);
}

int main(int argc, char *argv[]) {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    if (argc != 2) {
        fprintf(stderr, "Usage : %s <IP_address>\n", argv[0]);
        exit(1);
    }

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        error_handling("Socket creation error");

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = inet_addr(argv[1]);
    address.sin_port = htons(PORT);

    if (connect(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
        error_handling("Connection failed");

    printf("Connected to the server\n");

    while (1) {
        fputs("Enter message: ", stdout);
        fgets(buffer, BUFFER_SIZE, stdin);

        send(server_fd, buffer, strlen(buffer), 0);

        ssize_t n = recv(server_fd, buffer, BUFFER_SIZE, 0);
        if (n > 0) {
            printf("Received message from the server: %s", buffer);
        } else if (n == 0) {
            puts("Connection closed by the server");
            break;
        } else {
            perror("recv failed");
            break;
        }
    }

    close(server_fd);
    return 0;
}