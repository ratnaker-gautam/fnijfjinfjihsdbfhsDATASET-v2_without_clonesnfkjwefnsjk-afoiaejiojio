//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void reverseString(char* str, int length) {
    if (length <= 0) return;
    char temp = str[0];
    str[0] = str[length];
    str[length] = temp;
    reverseString(str + 1, length - 1);
}

void handleClient(int newSocket) {
    char buffer[BUFFER_SIZE] = {0};
    int valread;

    while ((valread = read(newSocket, buffer, sizeof(buffer))) > 0) {
        buffer[valread] = '\0'; // Null-terminate the received string
        if (strcmp(buffer, "exit") == 0) {
            printf("Client requested to exit.\n");
            break;
        }
        reverseString(buffer, valread - 1);
        printf("Reversed string sent: %s\n", buffer);
        send(newSocket, buffer, strlen(buffer), 0);
        memset(buffer, 0, sizeof(buffer)); // Clear buffer
    }
    close(newSocket);
}

int main() {
    int server_fd, newSocket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        if ((newSocket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        printf("Connection from : %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));
        handleClient(newSocket);
    }

    return 0;
}