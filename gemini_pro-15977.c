//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: post-apocalyptic
// In the desolate wasteland, a lonesome program emerges, an envoy of electronic desolation...

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main(int argc, char** argv) {
    // Establish a bunker-like connection to the wasteland's SMTP server...
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(25);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    // Initiate the apocalyptic handshake...
    char buffer[1024];
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server says: %s", buffer);

    // Send a HELO to announce our presence in this wretched realm...
    strcpy(buffer, "HELO wasteland\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Configure the email's origins and destination amidst the chaos...
    strcpy(buffer, "MAIL FROM: survivor@bunker.net\r\n");
    send(sock, buffer, strlen(buffer), 0);
    strcpy(buffer, "RCPT TO: scavenger@outpost.net\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Prepare the email's contents, a blend of hope and despair...
    strcpy(buffer, "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);
    strcpy(buffer, "Subject: Message from the Wasteland\r\n\r\n");
    send(sock, buffer, strlen(buffer), 0);
    strcpy(buffer, "In this desolate realm, we persist, fighting against the darkness.\n");
    send(sock, buffer, strlen(buffer), 0);
    strcpy(buffer, "May this message reach you, a beacon of resilience amidst the ruins.\r\n");
    send(sock, buffer, strlen(buffer), 0);
    strcpy(buffer, ".\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // End the transmission, fading into the desolate wasteland...
    strcpy(buffer, "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Close the connection, leaving behind a trail of binary dust...
    close(sock);

    return 0;
}