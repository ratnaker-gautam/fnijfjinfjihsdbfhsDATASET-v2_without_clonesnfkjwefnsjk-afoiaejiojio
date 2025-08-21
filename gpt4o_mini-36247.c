//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 587
#define BUFFER_SIZE 1024

void establish_connection(int *sockfd, struct sockaddr_in *server_addr) {
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(PORT);
    if(inet_pton(AF_INET, "smtp.gmail.com", &server_addr->sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        exit(EXIT_FAILURE);
    }
    
    if (connect(*sockfd, (struct sockaddr*)server_addr, sizeof(*server_addr)) < 0) {
        perror("Connection to the server failed");
        exit(EXIT_FAILURE);
    }
}

void send_mail(int sockfd) {
    char buffer[BUFFER_SIZE];
    
    // HELO Command
    write(sockfd, "HELO localhost\r\n", 16);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // AUTH LOGIN
    write(sockfd, "AUTH LOGIN\r\n", 13);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // Username
    write(sockfd, "dXNlcm5hbWU=\r\n", 16); // Replace "dXNlcm5hbWU=" with actual base64 encoded username
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // Password
    write(sockfd, "cGFzc3dvcmQ=\r\n", 16); // Replace "cGFzc3dvcmQ=" with actual base64 encoded password
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // MAIL FROM
    write(sockfd, "MAIL FROM:<sender@example.com>\r\n", 34);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // RCPT TO
    write(sockfd, "RCPT TO:<recipient@example.com>\r\n", 36);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // DATA
    write(sockfd, "DATA\r\n", 7);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // Email Content
    write(sockfd, "Subject: Test Mail\r\n\r\nThis is a test email sent using C.\r\n.\r\n", 70);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // QUIT
    write(sockfd, "QUIT\r\n", 7);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Establish a connection
    establish_connection(&sockfd, &server_addr);

    // Send an email
    send_mail(sockfd);

    // Clean up
    close(sockfd);
    return 0;
}