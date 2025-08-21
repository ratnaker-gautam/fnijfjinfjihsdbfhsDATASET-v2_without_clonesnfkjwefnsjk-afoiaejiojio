//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void sendEmail(int sock);
void handleError(const char *message);

int main() {
    struct sockaddr_in serverAddr;
    int sock;
    char *smtpServer = "smtp.example.com";  // Replace with real SMTP server

    // 1. In the aftermath of the apocalypse, we scour the debris for tech.
    // 2. Survivor's determination. We will connect to the SMTP server and send a message to your lost kin.

    // 3. Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        handleError("Unable to create socket, the world is crumbling!");
    }

    // 4. Prepare the server address structure
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(SMTP_PORT);
    serverAddr.sin_addr.s_addr = inet_addr("192.0.2.1"); // Use an actual IP after the fall

    // 5. Connect to the server
    if (connect(sock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        handleError("Connection failed, the end is near!");
    }

    // 6. Send an email if we can.
    sendEmail(sock);

    // 7. Close the socket
    close(sock);
    return 0;
}

void sendEmail(int sock) {
    char buffer[BUFFER_SIZE];
    
    // 8. Generating a humble message in desperate times.
    const char *from = "survivor@example.com";
    const char *to = "lost.kin@example.com";
    const char *subject = "Survival Message";
    const char *body = "The world has changed. We need to reunite!";
    
    // 9. Handshake with the SMTP server
    recv(sock, buffer, sizeof(buffer), 0); // Getting server response
    printf("%s", buffer);
    
    // 10. Send HELO command.
    snprintf(buffer, sizeof(buffer), "HELO localhost\r\n");
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // 11. Send MAIL FROM command.
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    // 12. Send RCPT TO command.
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // 13. Send DATA command.
    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // 14. Construct the email message.
    snprintf(buffer, sizeof(buffer), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", from, to, subject, body);
    
    // 15. Send the email message
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // 16. Send QUIT command
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
}

// Function to handle errors with a post-apocalyptic flair
void handleError(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}