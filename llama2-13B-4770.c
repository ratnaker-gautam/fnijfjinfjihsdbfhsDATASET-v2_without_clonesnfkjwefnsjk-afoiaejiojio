//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LENGTH 256
#define PORT 8080

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main() {
    struct email email;
    char buffer[MAX_LENGTH];
    int sock, len;

    // Initialize email struct
    email.from = "relax@chillmail.com";
    email.to = "chill@example.com";
    email.subject = "Hey, what's up?";
    email.message = "Just wanted to say hi!";

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1") // Replace with actual IP address
    };

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    // Send email
    strcpy(buffer, "HELO ChillMail\r\n");
    send(sock, buffer, strlen(buffer), 0);

    strcpy(buffer, "MAIL FROM:<");
    strcat(buffer, email.from);
    strcat(buffer, ">\r\n");
    send(sock, buffer, strlen(buffer), 0);

    strcpy(buffer, "RCPT TO:<");
    strcat(buffer, email.to);
    strcat(buffer, ">\r\n");
    send(sock, buffer, strlen(buffer), 0);

    strcpy(buffer, "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);

    strcat(buffer, "Subject: ");
    strcat(buffer, email.subject);
    strcat(buffer, "\r\n");
    strcat(buffer, "Message: ");
    strcat(buffer, email.message);
    strcat(buffer, "\r\n");
    send(sock, buffer, strlen(buffer), 0);

    strcpy(buffer, "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Close socket
    close(sock);

    return 0;
}