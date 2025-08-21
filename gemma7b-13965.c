//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <time.h>

#define PORT 8080
#define MAX_CONN 10

int main() {
    int sockfd, newsockfd, pid, yes_no;
    char buffer[1024], ip[256], hostname[256];
    struct sockaddr_in server_addr, client_addr;
    time_t t;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Get the client's IP address and hostname
        gethostname(client_addr.sin_addr.s_addr, hostname);
        inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));

        // Get the time
        t = time(NULL);

        // Create a log entry
        sprintf(buffer, "Time: %s, IP: %s, Hostname: %s, Connection established", ctime(&t), ip, hostname);
        write(newsockfd, buffer, strlen(buffer));

        // Fork the client connection
        pid = fork();

        // If the fork is successful, the parent continues to listen for connections
        if (pid == 0) {
            // Close the client socket
            close(newsockfd);

            // Do something with the client connection, such as logging or tracking
            printf("Client connected: %s, %s\n", ip, hostname);
            exit(0);
        } else if (pid < 0) {
            perror("Error forking");
            close(newsockfd);
            continue;
        }

        // Close the client socket
        close(newsockfd);
    }

    return 0;
}