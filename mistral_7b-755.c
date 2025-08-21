//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *message);

int main(int argc, char *argv[]) {
    int sock = 0, opt = 1;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];

    if (argc != 2) {
        printf("Usage : %s <IP_address>\n", argv[0]);
        exit(1);
    }

    // Socket creation and verification
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == 0) {
        error_handling("Socket creation error");
    }

    // Set options on the socket
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, sizeof(opt), 0)) {
        error_handling("Setsockopt");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("Connection Failed");
    }

    // Send a message to the server
    char message[100] = "Hello, beautiful world!";
    send(sock, message, strlen(message), 0);

    // Receive a message from the server
    int received = recv(sock, buffer, BUFFER_SIZE, 0);
    if (received > 0) {
        printf("Message from server : %s\n", buffer);
    } else if (received < 0) {
        error_handling("recv error");
    }

    // Close the socket
    close(sock);

    return 0;
}

void error_handling(const char *message) {
    fputs(message, stderr);
    fputs("\n", stderr);
    exit(1);
}