//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define PORT_RANGE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        return 1;
    }

    char buffer[1024];
    printf("Connected by %s\n", inet_ntoa(client_addr.sin_addr));

    for (int i = 0; i < PORT_RANGE; i++) {
        struct sockaddr_in port;
        port.sin_family = AF_INET;
        port.sin_port = htons(i);
        if (connect(client_sock, (struct sockaddr *)&port, sizeof(port)) < 0) {
            continue;
        }
        printf("Port %d is open\n", ntohs(port.sin_port));
        close(client_sock);
    }

    close(sock);
    close(client_sock);
    return 0;
}