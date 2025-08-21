//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Function prototypes
int create_socket(int port);
void error_handling(char *message);

int main(int argc, char *argv[]) {
    int sock = 0;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    sock = create_socket(8080);

    if (sock == -1) {
        printf("Failed to create socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    while (1) {
        send(sock, "Hello, World!", strlen("Hello, World!"), 0);
        recv(sock, buffer, BUFFER_SIZE, 0);
        printf("Received: %s\n", buffer);
    }

    close(sock);
    return 0;
}

int create_socket(int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        error_handling("socket failed");
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("connect failed");
        close(sock);
        return -1;
    }

    return sock;
}

void error_handling(char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(1);
}