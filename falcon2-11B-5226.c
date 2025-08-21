//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_RULES 10

struct firewall_rule {
    char ip_address[16];
    char port_number[5];
    char action[5];
};

struct firewall_rule rules[MAX_RULES];

void accept_connection(int client_socket) {
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    if (getsockname(client_socket, (struct sockaddr *)&client_addr, &client_addr_len) == -1) {
        perror("getsockname");
        return;
    }

    char data[1024];
    int bytes_read = read(client_socket, data, sizeof(data));

    for (int i = 0; i < MAX_RULES; i++) {
        if (strcmp(rules[i].ip_address, client_addr.sin_addr.s_addr) == 0 && strcmp(rules[i].port_number, inet_ntoa(client_addr.sin_addr)) == 0) {
            switch (rules[i].action[0]) {
                case 'r':
                    write(client_socket, "Rejected", strlen("Rejected"));
                    close(client_socket);
                    return;
                case 'a':
                    write(client_socket, "Accepted", strlen("Accepted"));
                    close(client_socket);
                    return;
                default:
                    printf("Unknown action: %s\n", rules[i].action);
            }
        }
    }

    write(client_socket, "Accepted", strlen("Accepted"));
    close(client_socket);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return 1;
    }

    if (listen(server_socket, 5) == -1) {
        perror("listen");
        return 1;
    }

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        accept_connection(client_socket);
    }

    return 0;
}