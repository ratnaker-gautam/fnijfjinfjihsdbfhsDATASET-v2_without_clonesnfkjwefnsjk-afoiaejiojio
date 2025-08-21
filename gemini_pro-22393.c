//GEMINI-pro DATASET v1.0 Category: Networking ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// Introspective macros to simplify error handling
#define CHECK(expression)      \
    if (!(expression)) {       \
        perror(#expression);   \
        exit(1);               \
    }

// Introspective function to send data
ssize_t send_all(int sock, const void *buf, size_t len) {
    size_t total_sent = 0;
    while (total_sent < len) {
        ssize_t sent = send(sock, buf + total_sent, len - total_sent, 0);
        if (sent < 0) {
            perror("send");
            return -1;
        }
        total_sent += sent;
    }
    return total_sent;
}

// Introspective function to receive data
ssize_t recv_all(int sock, void *buf, size_t len) {
    size_t total_received = 0;
    while (total_received < len) {
        ssize_t received = recv(sock, buf + total_received, len - total_received, 0);
        if (received < 0) {
            perror("recv");
            return -1;
        }
        total_received += received;
    }
    return total_received;
}

int main() {
    // Introspective socket creation
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    CHECK(sock >= 0);

    // Introspective address binding
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(12345);
    CHECK(bind(sock, (struct sockaddr *)&addr, sizeof(addr)) >= 0);

    // Introspective listening for connections
    CHECK(listen(sock, 5) >= 0);

    // Introspective loop to handle multiple connections
    for (;;) {
        // Introspective client socket acceptance
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
        CHECK(client_sock >= 0);

        // Introspective printing of client address
        char client_ip[INET_ADDRSTRLEN];
        CHECK(inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip)));
        printf("Received connection from %s:%d\n", client_ip, ntohs(client_addr.sin_port));

        // Introspective receiving and echo of data
        char buf[1024];
        while (1) {
            ssize_t bytes_received = recv_all(client_sock, buf, sizeof(buf));
            if (bytes_received < 0) {
                perror("recv_all");
                break;
            } else if (bytes_received == 0) {
                printf("Client disconnected\n");
                break;
            }
            printf("Received: %s\n", buf);
            ssize_t bytes_sent = send_all(client_sock, buf, bytes_received);
            if (bytes_sent < 0) {
                perror("send_all");
                break;
            }
        }

        // Introspective client socket closure
        CHECK(close(client_sock) >= 0);
    }

    // Introspective server socket closure
    CHECK(close(sock) >= 0);

    return 0;
}