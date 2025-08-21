//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: retro
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define MAX_CONN 50
#define PORT 8080

struct conn {
    int sock;
    struct sockaddr_in client_addr;
    char client_name[50];
};

int main(void) {
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in listen_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };

    bind(listen_sock, (struct sockaddr*) &listen_addr, sizeof(listen_addr));
    listen(listen_sock, 3);

    while (1) {
        struct conn new_conn;
        socklen_t client_len = sizeof(new_conn.client_addr);
        new_conn.sock = accept(listen_sock, (struct sockaddr*) &new_conn.client_addr, &client_len);

        // Print client address and name
        printf("New connection from %s:%d\n",
            inet_ntoa(new_conn.client_addr.sin_addr),
            ntohs(new_conn.client_addr.sin_port));

        // Check if client is from trusted list
        if (strcmp(new_conn.client_name, "trusted_client") != 0) {
            // Deny connection if not from trusted list
            close(new_conn.sock);
            continue;
        }

        // Allow connection if from trusted list
        char buffer[256];
        read(new_conn.sock, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Send response back to client
        char* message = "Hello, trusted client!";
        send(new_conn.sock, message, strlen(message), 0);
    }

    return 0;
}