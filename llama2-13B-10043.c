//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAX_LENGTH 256

struct email {
    char from[50];
    char to[50];
    char subject[50];
    char message[MAX_LENGTH];
};

int main() {
    struct email email;
    int sock, client_sock;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }
    memset(&email, 0, sizeof(email));
    printf("Enter sender's email: ");
    fgets(email.from, 50, stdin);
    printf("Enter recipient's email: ");
    fgets(email.to, 50, stdin);
    printf("Enter subject: ");
    fgets(email.subject, 50, stdin);
    printf("Enter message: ");
    fgets(email.message, MAX_LENGTH, stdin);
    sendmail(email.from, email.to, email.subject, email.message);
    close(sock);
    return 0;
}

void sendmail(char *from, char *to, char *subject, char *message) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    char buffer[512];

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // Compose the email message
    snprintf(buffer, 512, "From: %s\r\nTo: %s\r\nSubject: %s\r\n%s",
             from, to, subject, message);

    // Send the email message
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send failed");
        exit(1);
    }

    // Close the connection
    close(sock);
}