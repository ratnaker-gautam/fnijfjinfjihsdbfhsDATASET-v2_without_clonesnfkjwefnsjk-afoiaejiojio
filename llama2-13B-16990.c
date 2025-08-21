//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_NAME_LEN 20
#define MAX_CLIENT_ADDR_LEN 40

struct client_info {
    char name[MAX_CLIENT_NAME_LEN];
    struct sockaddr_in address;
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 1;
    }

    struct client_info *clients = malloc(10 * sizeof(struct client_info));
    if (clients == NULL) {
        perror("memory allocation failed");
        return 1;
    }

    int client_count = 0;
    while (1) {
        int client_fd = accept(sock, NULL, NULL);
        if (client_fd < 0) {
            perror("accept failed");
            break;
        }

        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        getpeername(client_fd, NULL, &client_addr_len);
        getpeername(client_fd, &client_addr, &client_addr_len);

        char client_name[MAX_CLIENT_NAME_LEN];
        int client_port = ntohs(client_addr.sin_port);
        printf("New client connection from %s on port %d\n",
            inet_ntoa(client_addr.sin_addr), client_port);

        // Scan the client's IP address and port
        char *ip_str = inet_ntoa(client_addr.sin_addr);
        char *port_str = printf("%d", client_port);
        char full_str[MAX_CLIENT_ADDR_LEN];
        sprintf(full_str, "%s%s", ip_str, port_str);
        printf("Client IP: %s\n", full_str);

        // Add the client to the list
        clients[client_count].name[0] = '\0';
        strcpy(clients[client_count].name, client_name);
        clients[client_count].address = client_addr;
        client_count++;

        // Handle the client
        handle_client(client_fd, clients, client_count);
    }

    free(clients);
    close(sock);
    return 0;
}

void handle_client(int client_fd, struct client_info *clients, int client_count) {
    // Handle the client here
    printf("Client %d connected\n", client_count);

    // Close the client connection when done
    close(client_fd);
}