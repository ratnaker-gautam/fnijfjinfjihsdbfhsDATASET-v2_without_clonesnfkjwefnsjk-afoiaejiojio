//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define PORT 25
#define MAX_BUFFER_SIZE 1024
#define MAX_EMAIL_SIZE 1000

int createSocket();
int connectToServer(char* serverName);
void sendEmail(int sockfd, char* email);
int receiveEmail(int sockfd, char* email);
void closeConnection(int sockfd);

int main() {
    // Create socket
    int sockfd = createSocket();

    // Connect to server
    int connectionStatus = connectToServer("smtp.example.com");

    // Send email
    sendEmail(sockfd, "sender@example.com");

    // Receive email
    char email[MAX_EMAIL_SIZE];
    int emailSize = receiveEmail(sockfd, email);

    // Close connection
    closeConnection(sockfd);

    return 0;
}

int createSocket() {
    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("Error creating socket");
        return -1;
    }

    return sockfd;
}

int connectToServer(char* serverName) {
    // Create sockaddr_in struct
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr(serverName);

    // Connect to server
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("Error creating socket");
        return -1;
    }

    if (connect(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Error connecting to server");
        return -1;
    }

    return sockfd;
}

void sendEmail(int sockfd, char* email) {
    // Send email
    char command[MAX_BUFFER_SIZE] = "HELO localhost\r\n";
    send(sockfd, command, strlen(command), 0);

    char recipient[MAX_EMAIL_SIZE] = "recipient@example.com";
    char subject[MAX_EMAIL_SIZE] = "Subject: Test Email\r\n";
    char message[MAX_EMAIL_SIZE] = "This is a test email.\r\n.\r\n";

    char emailBuffer[MAX_EMAIL_SIZE];
    sprintf(emailBuffer, "MAIL FROM:<%s>\r\n", email);
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);

    sprintf(emailBuffer, "RCPT TO:<%s>\r\n", recipient);
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);

    sprintf(emailBuffer, "DATA\r\n");
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);

    sprintf(emailBuffer, "From: %s\r\n", email);
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);

    sprintf(emailBuffer, "To: %s\r\n", recipient);
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);

    sprintf(emailBuffer, "Subject: %s\r\n", subject);
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);

    sprintf(emailBuffer, "Date: %s\r\n", "date");
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);

    sprintf(emailBuffer, "Message-ID: %s\r\n", "message-id");
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);

    sprintf(emailBuffer, "Content-Type: text/plain; charset=UTF-8\r\n");
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);

    sprintf(emailBuffer, "\r\n%s\r\n.", message);
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);

    sprintf(emailBuffer, ".\r\n.\r\n");
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);

    sprintf(emailBuffer, "QUIT\r\n");
    send(sockfd, emailBuffer, strlen(emailBuffer), 0);
}

int receiveEmail(int sockfd, char* email) {
    // Receive email
    char buffer[MAX_BUFFER_SIZE];
    int bufferSize = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);

    if (bufferSize < 0) {
        perror("Error receiving email");
        return -1;
    }

    if (strstr(buffer, "250 OK")) {
        char emailBuffer[MAX_EMAIL_SIZE];
        strncpy(emailBuffer, buffer + strlen("250 OK: "), MAX_EMAIL_SIZE - 1);

        strncpy(email, emailBuffer, strlen(emailBuffer));
    }

    return bufferSize;
}

void closeConnection(int sockfd) {
    // Close connection
    close(sockfd);
}