//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>

#define PORT_TO_BLOCK 8080
#define LOG_FILE "firewall.log"
#define BUFFER_SIZE 1024

void log_traffic(const char* ip_address, int port, const char* action) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file) {
        fprintf(log_file, "Action: %s, IP: %s, Port: %d\n", action, ip_address, port);
        fclose(log_file);
    } else {
        perror("Could not open log file");
    }
}

int is_port_blocked(int port) {
    return port == PORT_TO_BLOCK;
}

void surprise_firewall_sock() {
    printf("Surprise! You’ve activated the Firewall!\n");
    printf("Blocking traffic on port %d...\n", PORT_TO_BLOCK);
}

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int port;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        return EXIT_FAILURE;
    }
    
    // Prepare server address
    bzero((char*)&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8888); // Listen on port 8888

    // Bind the socket
    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error on binding");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    listen(sockfd, 5);
    surprise_firewall_sock();

    // Loop to accept incoming connections
    while (1) {
        printf("Ready to accept connections...\n");

        // Accept connection from client
        newsockfd = accept(sockfd, (struct sockaddr*)&client_addr, &client_len);
        if (newsockfd < 0) {
            perror("Error on accept");
            continue;
        }

        // Get client IP and port
        char *client_ip = inet_ntoa(client_addr.sin_addr);
        port = ntohs(client_addr.sin_port);

        if (is_port_blocked(port)) {
            printf("Blocked connection from %s:%d\n", client_ip, port);
            log_traffic(client_ip, port, "BLOCKED");
            close(newsockfd);
            printf("Connection closed. Phew! That was close...\n");
            continue;
        } else {
            printf("Accepted connection from %s:%d. All good here!\n", client_ip, port);
            log_traffic(client_ip, port, "ACCEPTED");
        }

        // Read data from the client
        bzero(buffer, BUFFER_SIZE);
        int n = read(newsockfd, buffer, BUFFER_SIZE - 1);
        if (n >= 0) {
            printf("Received: %s\n", buffer);
            // Here you could process the data or respond back...
        } else {
            perror("Error reading from socket");
        }

        // Close the connection
        close(newsockfd);
        printf("Connection closed, moving on...\n");
    }

    close(sockfd);
    return EXIT_SUCCESS;
}