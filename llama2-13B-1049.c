//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    int num_ports = 100;
    int port_range[num_ports];
    for (int i = 0; i < num_ports; i++) {
        port_range[i] = htons(i + 1);
    }

    if (listen(sock, num_ports) < 0) {
        perror("listen failed");
        return 1;
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        int client_port = ntohs(client_addr.sin_port);
        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), client_port);

        if (client_port < PORT_RANGE) {
            printf("Port %d is open\n", client_port);
        } else {
            printf("Port %d is closed\n", client_port);
        }

        close(client_sock);
    }

    return 0;
}