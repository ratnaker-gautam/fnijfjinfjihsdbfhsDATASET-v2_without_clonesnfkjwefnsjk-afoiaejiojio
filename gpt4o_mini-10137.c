//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

void connectToServer(int *sockfd, struct sockaddr_in *server_addr, const char *server_ip) {
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        perror("Socket creation failed! Oopsie!");
        exit(EXIT_FAILURE);
    }
    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(PORT);
    inet_pton(AF_INET, server_ip, &server_addr->sin_addr);

    if (connect(*sockfd, (struct sockaddr *)server_addr, sizeof(*server_addr)) < 0) {
        perror("Connection to POP3 server failed! Try again!");
        close(*sockfd);
        exit(EXIT_FAILURE);
    }
    printf("🎉 Connected to the POP3 server at %s! 🎉\n", server_ip);
}

void communicateWithServer(int sockfd) {
    char buffer[BUFFER_SIZE];
    
    // Reading welcome message
    read(sockfd, buffer, BUFFER_SIZE);
    printf("POP3 Server says: %s", buffer);

    // Sending USER command
    printf("Please enter your email username: ");
    char username[100];
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0; // Remove newline
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", username);
    send(sockfd, buffer, strlen(buffer), 0);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("Server response: %s", buffer);

    // Sending PASS command
    printf("Please enter your password: ");
    char password[100];
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline
    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", password);
    send(sockfd, buffer, strlen(buffer), 0);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("Server response: %s", buffer);

    // List messages
    snprintf(buffer, sizeof(buffer), "LIST\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    printf("Fetching your mail! 📬\n");
    
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int received = read(sockfd, buffer, BUFFER_SIZE);
        if (received <= 0 || strstr(buffer, "OK") != NULL) break; // Break on error or end
        printf("Email info: %s", buffer);
    }
    
    // Send QUIT command
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("Server response: %s", buffer);
    
    close(sockfd);
    printf("👋 Disconnected from the POP3 server! Have a great day! 🌼\n");
}

int main() {
    const char *server_ip = "127.0.0.1"; // Change to your POP3 server IP
    int sockfd;
    struct sockaddr_in server_addr;

    connectToServer(&sockfd, &server_addr, server_ip);
    communicateWithServer(sockfd);

    return 0;
}