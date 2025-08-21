//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>

#define PORT 1234
#define MAX_PACKET_SIZE 1024
#define TIMEOUT 5

int main() {
    int server_fd, client_fd, n;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket failed");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen failed");
        return 1;
    }

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addrlen);
        if (client_fd < 0) {
            perror("accept failed");
            continue;
        }

        printf("New client connected\n");
        while ((n = recv(client_fd, NULL, MAX_PACKET_SIZE, 0)) > 0) {
            printf("Received %d bytes: %s\n", n, NULL);
        }

        close(client_fd);
    }

    close(server_fd);
    return 0;
}