//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define LOG_FILE "firewall.log"

void log_event(const char *event) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }
    fprintf(log_file, "%s\n", event);
    fclose(log_file);
}

int is_ip_allowed(const char *ip) {
    // Simple IP filtering (only allow localhost for demonstration purposes)
    return strcmp(ip, "127.0.0.1") == 0;
}

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    char client_ip[INET_ADDRSTRLEN];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; 
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("Listen failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Firewall is running on port %d...\n", PORT);

    // Main loop to accept connections
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (newsockfd < 0) {
            perror("Accept failed");
            continue;
        }

        // Get client IP address
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));

        // Check if IP address is allowed
        if (is_ip_allowed(client_ip)) {
            log_event("Accepted connection from allowed IP");
            snprintf(buffer, sizeof(buffer), "Hello from the firewall, your IP is %s\n", client_ip);
            send(newsockfd, buffer, strlen(buffer), 0);
        } else {
            log_event("Denied connection from disallowed IP");
            snprintf(buffer, sizeof(buffer), "Your connection is denied.\n");
            send(newsockfd, buffer, strlen(buffer), 0);
        }

        close(newsockfd);
    }

    // Cleanup
    close(sockfd);
    return 0;
}