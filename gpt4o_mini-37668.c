//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

// The ultimate Mr. SMTP Client
void send_email(const char *host, const char *from, const char *to, const char *subject, const char *body) {
    int sock;
    struct sockaddr_in smtp_addr;

    // Create a socket, which is a fancy term for a communication channel
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Unable to create socket. Did you forget to install your network adapter?");
        exit(EXIT_FAILURE);
    }

    // Prepare the big brown envelope and fill in the details
    smtp_addr.sin_family = AF_INET;
    smtp_addr.sin_port = htons(SMTP_PORT);
    smtp_addr.sin_addr.s_addr = inet_addr(host);

    // Trying to deliver the email with some magic
    if (connect(sock, (struct sockaddr *)&smtp_addr, sizeof(smtp_addr)) < 0) {
        perror("Connection failed! Did the server just ghost me?");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Now we embark on the adventure of sending commands to our lovely email server 
    char buffer[1024];

    // Greeting the server
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
    send(sock, "EHLO localhost\r\n", 17, 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Send from address
    sprintf(buffer, "MAIL FROM:<%s>\r\n", from);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Send to address
    sprintf(buffer, "RCPT TO:<%s>\r\n", to);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Starting the email data
    send(sock, "DATA\r\n", 7, 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending the email content
    sprintf(buffer, "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Bye-bye message because we don't want to overstay our welcome
    send(sock, "QUIT\r\n", 7, 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Close the socket, because we don't like to leave things hanging
    close(sock);
    printf("Email successfully sent! Or at least I hope so...\n");
}

int main() {
    // Time to send the biggest digital love note of your life!
    const char *smtp_host = "127.0.0.1";   // Change this to your SMTP server!
    const char *sender_email = "you@example.com"; // Actual sender
    const char *receiver_email = "friend@example.com"; // Actual receiver
    const char *email_subject = "Hello from SMTP Client (and not an alien!)";
    const char *email_body = "This email was sent by an SMTP Client written in C!\n"
                             "No aliens were harmed during the making of this email.\n"
                             "Disclaimer: If you received this by accident, well, that's awkward.";

    // Here we go! Execute the plan!
    send_email(smtp_host, sender_email, receiver_email, email_subject, email_body);
    
    return 0;
}