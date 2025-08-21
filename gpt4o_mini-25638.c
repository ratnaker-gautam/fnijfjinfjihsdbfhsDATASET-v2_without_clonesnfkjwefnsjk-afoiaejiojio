//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void sendEmail(int sockfd, const char *email) {
    send(sockfd, email, strlen(email), 0);
    printf("Email sent successfully!\n");
}

void receiveResponse(int sockfd) {
    char buffer[BUFFER_SIZE] = {0};
    int valread = read(sockfd, buffer, BUFFER_SIZE);
    printf("Server response: %s\n", buffer);
}

int createSocket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

void connectToServer(int sockfd, const char *ip, int port) {
    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0) {
        perror("Connection to the server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
}

void composeEmail(char *email, const char *from, const char *to, const char *subject, const char *body) {
    sprintf(email, "From: %s\nTo: %s\nSubject: %s\n\n%s", from, to, subject, body);
}

int main() {
    const char *server_ip = "127.0.0.1";  // Local host
    int sockfd = createSocket();
    connectToServer(sockfd, server_ip, PORT);
    
    char email[BUFFER_SIZE];
    const char *from = "sender@example.com";
    const char *to = "receiver@example.com";
    const char *subject = "Hello from C Email Client";
    const char *body = "This is a test email sent from a C program.";

    composeEmail(email, from, to, subject, body);
    
    sendEmail(sockfd, email);
    receiveResponse(sockfd);
    
    close(sockfd);
    return 0;
}