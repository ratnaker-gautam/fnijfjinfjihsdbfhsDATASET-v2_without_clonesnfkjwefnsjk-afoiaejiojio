//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define ALLOW_LIST_SIZE 5

typedef struct {
    char *allowed_ips[ALLOW_LIST_SIZE];
    int count;
} Firewall;

void initialize_firewall(Firewall *fw) {
    fw->allowed_ips[0] = "192.168.1.2"; // Example allowed IP
    fw->allowed_ips[1] = "192.168.1.3"; // Example allowed IP
    fw->allowed_ips[2] = "192.168.1.4"; // Example allowed IP
    fw->allowed_ips[3] = "192.168.1.5"; // Example allowed IP
    fw->allowed_ips[4] = "192.168.1.6"; // Example allowed IP
    fw->count = ALLOW_LIST_SIZE;
}

int is_ip_allowed(Firewall *fw, const char *ip) {
    for (int i = 0; i < fw->count; i++) {
        if (strcmp(fw->allowed_ips[i], ip) == 0) {
            return 1; // Allowed
        }
    }
    return 0; // Not allowed
}

void handle_connection(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};
    read(client_socket, buffer, BUFFER_SIZE);
    printf("Received: %s\n", buffer);
    send(client_socket, "Connection accepted", strlen("Connection accepted"), 0);
    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char client_ip[INET_ADDRSTRLEN];
    Firewall firewall;

    initialize_firewall(&firewall);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Firewall listening on port %d...\n", PORT);

    while (1) {
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        inet_ntop(AF_INET, &address.sin_addr, client_ip, sizeof(client_ip));
        printf("Connection attempt from %s\n", client_ip);

        if (is_ip_allowed(&firewall, client_ip)) {
            printf("IP %s is allowed. Handling connection...\n", client_ip);
            handle_connection(client_socket);
        } else {
            printf("IP %s is banned. Closing connection...\n", client_ip);
            send(client_socket, "Connection denied", strlen("Connection denied"), 0);
            close(client_socket);
        }
    }

    close(server_fd);
    return 0;
}