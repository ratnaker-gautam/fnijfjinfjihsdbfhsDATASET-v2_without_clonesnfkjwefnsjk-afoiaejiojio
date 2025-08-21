//Code Llama-13B DATASET v1.0 Category: Drone Remote Control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        return 1;
    }

    printf("Connected to server %s\n", argv[1]);

    while (1) {
        char buffer[1024];
        int n = recv(sock, buffer, sizeof(buffer), 0);
        if (n < 0) {
            perror("recv failed");
            return 1;
        }
        if (n == 0) {
            printf("Server disconnected\n");
            return 1;
        }
        printf("Received %d bytes: %s\n", n, buffer);

        if (strcmp(buffer, "quit") == 0) {
            break;
        }

        char *response = "Hello, client!";
        n = send(sock, response, strlen(response), 0);
        if (n < 0) {
            perror("send failed");
            return 1;
        }
    }

    close(sock);
    return 0;
}