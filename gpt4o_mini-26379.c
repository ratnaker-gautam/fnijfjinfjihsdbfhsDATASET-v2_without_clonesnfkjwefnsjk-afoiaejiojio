//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define MAX_CONNECTIONS 5

typedef struct {
    char *server;
    char *from;
    char *to;
    char *subject;
    char *body;
} Email;

void *send_email(void *arg) {
    Email *email = (Email *)arg;
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[1024];
    char message[1024];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    // Setup server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(587); // SMTP port
    inet_pton(AF_INET, email->server, &server_addr.sin_addr);

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the SMTP server failed");
        close(sockfd);
        pthread_exit(NULL);
    }

    // Receive server response
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Start SMTP communication
    snprintf(message, sizeof(message), "HELO localhost\r\n");
    send(sockfd, message, strlen(message), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    snprintf(message, sizeof(message), "MAIL FROM:<%s>\r\n", email->from);
    send(sockfd, message, strlen(message), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    snprintf(message, sizeof(message), "RCPT TO:<%s>\r\n", email->to);
    send(sockfd, message, strlen(message), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    snprintf(message, sizeof(message), "DATA\r\n");
    send(sockfd, message, strlen(message), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    snprintf(message, sizeof(message), "Subject: %s\r\n\r\n%s\r\n.\r\n", email->subject, email->body);
    send(sockfd, message, strlen(message), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    snprintf(message, sizeof(message), "QUIT\r\n");
    send(sockfd, message, strlen(message), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    close(sockfd);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_CONNECTIONS];
    Email emails[MAX_CONNECTIONS];
    int i;

    for (i = 0; i < MAX_CONNECTIONS; ++i) {
        emails[i].server = "smtp.example.com"; // Replace with your SMTP server
        emails[i].from = "sender@example.com"; // Replace with sender's email
        emails[i].to = "recipient@example.com"; // Replace with recipient's email
        emails[i].subject = "Test Email";
        emails[i].body = "This is a test email sent from a multi-threaded SMTP client.";
        
        if (pthread_create(&threads[i], NULL, send_email, (void *)&emails[i]) != 0) {
            perror("Failed to create thread");
        }
    }

    // Wait for all threads to finish
    for (i = 0; i < MAX_CONNECTIONS; ++i) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}