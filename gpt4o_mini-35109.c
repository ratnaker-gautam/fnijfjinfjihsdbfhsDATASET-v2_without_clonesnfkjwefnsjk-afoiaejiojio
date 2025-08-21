//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 4096
#define MAX_LOGS 100
#define BLACKLIST_FILE "blacklist.txt"

typedef struct {
    char ip[INET_ADDRSTRLEN];
    int count;
} IntrusionLog;

IntrusionLog logs[MAX_LOGS];
int log_count = 0;

void log_ip(const char *ip) {
    for (int i = 0; i < log_count; i++) {
        if (strcmp(logs[i].ip, ip) == 0) {
            logs[i].count++;
            return;
        }
    }
    strcpy(logs[log_count].ip, ip);
    logs[log_count].count = 1;
    log_count++;
}

void block_ips(const char *filename) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("Failed to open blacklist file");
        return;
    }

    for (int i = 0; i < log_count; i++) {
        if (logs[i].count > 5) { // Threshold for blocking
            fprintf(file, "%s\n", logs[i].ip);
            printf("Blocked IP: %s\n", logs[i].ip);
        }
    }
    fclose(file);
}

void setup_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options error");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        int valread = read(new_socket, buffer, BUFFER_SIZE);
        buffer[valread] = '\0';
        printf("Received: %s\n", buffer);

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &address.sin_addr, client_ip, sizeof(client_ip));
        printf("Client IP: %s\n", client_ip);

        log_ip(client_ip);
        block_ips(BLACKLIST_FILE);

        char *response = "HTTP/1.1 200 OK\n\nReceived your request!";
        send(new_socket, response, strlen(response), 0);
        close(new_socket);
    }
}

int main() {
    printf("Starting Intrusion Detection System...\n");
    setup_server();
    return 0;
}