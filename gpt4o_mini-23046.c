//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

const char* mailFrom = "romeo@verona.com";
const char* mailTo = "juliet@verona.com";

void clearBuffer(char *buffer) {
    memset(buffer, 0, BUFFER_SIZE);
}

void handleError(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void sendCommand(int socket, const char* command) {
    send(socket, command, strlen(command), 0);
}

void readResponse(int socket) {
    char buffer[BUFFER_SIZE];
    clearBuffer(buffer);
    
    recv(socket, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
}

int main() {
    // In fair Verona, where we lay our scene...
    int smtp_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (smtp_socket == -1) handleError("Socket creation failed");

    // Now the two houses, both alike in dignity...
    struct sockaddr_in smtp_server;
    smtp_server.sin_family = AF_INET;
    smtp_server.sin_port = htons(SMTP_PORT);
    smtp_server.sin_addr.s_addr = inet_addr("127.0.0.1"); // Assuming SMTP server is local

    // To this end, the fair Juliet shall wait...
    if (connect(smtp_socket, (struct sockaddr *) &smtp_server, sizeof(smtp_server)) == -1) 
        handleError("Connection failed");

    // Hark! The noble greeting from the mouth of the machine...
    readResponse(smtp_socket);
    sendCommand(smtp_socket, "HELO verona.com\r\n");
    readResponse(smtp_socket);

    // Romeo, dear prince of this forsaken town...
    sendCommand(smtp_socket, "MAIL FROM:<romeo@verona.com>\r\n");
    readResponse(smtp_socket);
    
    // Sweet Juliet, hear Romeo's tender call..
    sendCommand(smtp_socket, "RCPT TO:<juliet@verona.com>\r\n");
    readResponse(smtp_socket);

    // To betray the stars, to send thee a missive...
    sendCommand(smtp_socket, "DATA\r\n");
    readResponse(smtp_socket);

    // Herein lies the heart of Romeo's heart!
    sendCommand(smtp_socket, "Subject: A Letter to Juliet\r\n");
    sendCommand(smtp_socket, "\r\n"); // End of headers
    sendCommand(smtp_socket, "Oh sweet Juliet,\r\n");
    sendCommand(smtp_socket, "With every moment, my heart doth yearn for thee.\r\n");
    sendCommand(smtp_socket, "Forever yours,\r\n");
    sendCommand(smtp_socket, "Romeo\r\n");
    sendCommand(smtp_socket, ".\r\n"); // End of message
    readResponse(smtp_socket);

    // And thus, the message doth make its way...
    sendCommand(smtp_socket, "QUIT\r\n");
    readResponse(smtp_socket);

    // So we part, the lovers met through code...
    close(smtp_socket);
    return 0;
}