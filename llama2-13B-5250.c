//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 25
#define MAX_MESSAGE_LENGTH 256

struct email {
    char from[50];
    char to[50];
    char subject[50];
    char message[MAX_MESSAGE_LENGTH];
};

int main() {
    int sock;
    struct email email;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Connect to the email server
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("email-server-ip")
    };
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        exit(1);
    }

    // Send the email
    email.from[0] = 'j';
    email.from[1] = 'o';
    email.from[2] = 'e';
    email.from[3] = 'n';
    email.from[4] = 'o';
    email.to[0] = 'r';
    email.to[1] = 'e';
    email.to[2] = 'c';
    email.to[3] = 't';
    email.subject[0] = 't';
    email.subject[1] = 'e';
    email.subject[2] = 's';
    email.subject[3] = 't';
    email.message[0] = 'h';
    email.message[1] = 'e';
    email.message[2] = 'l';
    email.message[3] = 'l';
    email.message[4] = 'o';

    send(sock, &email, sizeof(email), 0);

    // Receive the email
    struct email received_email;
    recv(sock, &received_email, sizeof(received_email), 0);

    // Print the received email
    printf("Received email from %s to %s with subject %s and message %s\n",
           received_email.from, received_email.to, received_email.subject, received_email.message);

    // Close the socket
    close(sock);

    return 0;
}