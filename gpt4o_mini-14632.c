//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void block_ip(const char *ip) {
    printf("Blocking IP: %s\n", ip);
    char command[256];
    snprintf(command, sizeof(command), "iptables -A INPUT -s %s -j DROP", ip);
    system(command);
}

void unblock_ip(const char *ip) {
    printf("Unblocking IP: %s\n", ip);
    char command[256];
    snprintf(command, sizeof(command), "iptables -D INPUT -s %s -j DROP", ip);
    system(command);
}

void log_activity(const char *activity) {
    FILE *log_file = fopen("firewall.log", "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return;
    }
    fprintf(log_file, "%s\n", activity);
    fclose(log_file);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};
    char ip[INET_ADDRSTRLEN];
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    if (getpeername(client_socket, (struct sockaddr*)&client_addr, &addr_len) == -1) {
        perror("getpeername failed");
        return;
    }
    
    inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));

    int read_size = read(client_socket, buffer, BUFFER_SIZE);
    if (read_size > 0) {
        buffer[read_size] = '\0';
        log_activity(buffer);
        if (strstr(buffer, "BLOCK") != NULL) {
            block_ip(ip);
        } else if (strstr(buffer, "UNBLOCK") != NULL) {
            unblock_ip(ip);
        }
        printf("Received: %s from %s\n", buffer, ip);
    }

    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Firewall running on port %d\n", PORT);
    while (1) {
        client_socket = accept(server_fd, (struct sockaddr*)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }
        handle_client(client_socket);
    }

    close(server_fd);
    return 0;
}