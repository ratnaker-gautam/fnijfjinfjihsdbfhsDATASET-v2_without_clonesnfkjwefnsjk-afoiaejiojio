//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    // Socket creation
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == -1) {
        perror("Socket creation failed");
        return -1;
    }

    // Server address and port
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serverAddr.sin_port = htons(25);

    // Connect to the server
    if (connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == -1) {
        perror("Connection failed");
        return -1;
    }

    // Send HELO command
    char helo[] = "HELO client\r\n";
    if (send(clientSocket, helo, strlen(helo), 0) == -1) {
        perror("HELO command failed");
        return -1;
    }

    // Receive server response
    char serverResponse[1024];
    if (recv(clientSocket, serverResponse, sizeof(serverResponse), 0) == -1) {
        perror("Server response failed");
        return -1;
    }

    // Send MAIL FROM command
    char mailFrom[1024];
    sprintf(mailFrom, "MAIL FROM: <sender@example.com>\r\n");
    if (send(clientSocket, mailFrom, strlen(mailFrom), 0) == -1) {
        perror("MAIL FROM command failed");
        return -1;
    }

    // Receive server response
    if (recv(clientSocket, serverResponse, sizeof(serverResponse), 0) == -1) {
        perror("Server response failed");
        return -1;
    }

    // Send RCPT TO command
    char rcptTo[1024];
    sprintf(rcptTo, "RCPT TO: <recipient@example.com>\r\n");
    if (send(clientSocket, rcptTo, strlen(rcptTo), 0) == -1) {
        perror("RCPT TO command failed");
        return -1;
    }

    // Receive server response
    if (recv(clientSocket, serverResponse, sizeof(serverResponse), 0) == -1) {
        perror("Server response failed");
        return -1;
    }

    // Send DATA command
    char data[] = "DATA\r\n";
    if (send(clientSocket, data, strlen(data), 0) == -1) {
        perror("DATA command failed");
        return -1;
    }

    // Receive server response
    if (recv(clientSocket, serverResponse, sizeof(serverResponse), 0) == -1) {
        perror("Server response failed");
        return -1;
    }

    // Send email body
    char emailBody[] = "This is the email body.\r\n";
    if (send(clientSocket, emailBody, strlen(emailBody), 0) == -1) {
        perror("Email body failed");
        return -1;
    }

    // Send QUIT command
    char quit[] = "QUIT\r\n";
    if (send(clientSocket, quit, strlen(quit), 0) == -1) {
        perror("QUIT command failed");
        return -1;
    }

    // Close the socket
    close(clientSocket);

    return 0;
}