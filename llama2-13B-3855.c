//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct server_data {
    int sock;
    struct sockaddr_in server_addr;
    socklen_t client_len;
    char buffer[1024];
};

void handle_client(int sock) {
    char buffer[1024];
    socklen_t client_len = sizeof(buffer);
    memset(buffer, 0, sizeof(buffer));
    recvfrom(sock, buffer, client_len, 0, (struct sockaddr *)NULL, &client_len);
    printf("Client message: %s\n", buffer);
    sendto(sock, "Hello, client!", 13, 0, (struct sockaddr *)NULL, sizeof(struct sockaddr_in));
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT),
    };
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[1024];

    // Listen for incoming connections
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accept an incoming connection
    sock = accept(sock, (struct sockaddr *)NULL, &client_len);
    if (sock < 0) {
        perror("accept failed");
        exit(1);
    }

    // Handle the client connection
    handle_client(sock);

    // Close the client socket
    close(sock);

    return 0;
}