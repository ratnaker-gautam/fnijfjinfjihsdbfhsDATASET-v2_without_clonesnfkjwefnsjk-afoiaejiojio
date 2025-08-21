//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: lively
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main() {
    // Let's start by creating a socket that we'll use to talk to the SMTP server.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Now we need to figure out where the SMTP server is located. We'll use the IP address 127.0.0.1, which is the loopback address and points to our own computer.
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25); // SMTP servers typically listen on port 25
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Time to connect to the SMTP server!
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Now that we're connected, let's send a HELO command to the server. This tells the server who we are and that we want to start a conversation.
    char buffer[1024];
    sprintf(buffer, "HELO localhost\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // The server should respond with a welcome message. Let's read it and print it out.
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buffer);

    // Now we need to send the MAIL FROM command, which tells the server who the email is from.
    sprintf(buffer, "MAIL FROM: <sender@example.com>\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Again, the server should respond with a message. Let's read it and print it out.
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buffer);

    // Next, we need to send the RCPT TO command, which tells the server who the email is to.
    sprintf(buffer, "RCPT TO: <recipient@example.com>\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // One more response from the server. Let's read it and print it out.
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buffer);

    // Now we need to send the DATA command, which tells the server that we're about to send the email data.
    sprintf(buffer, "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // The server should respond with a message. Let's read it and print it out.
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buffer);

    // Now we can finally send the email data. We'll just send a simple text message for now.
    sprintf(buffer, "Subject: Test email\r\n\r\nThis is a test email.\r\n.\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // The server should respond with a message. Let's read it and print it out.
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buffer);

    // Finally, we need to send the QUIT command to tell the server that we're done.
    sprintf(buffer, "QUIT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // The server should respond with a message. Let's read it and print it out.
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buffer);

    // And that's it! We've successfully sent an email using a SMTP client.

    // Don't forget to clean up by closing the socket.
    close(sockfd);

    return 0;
}