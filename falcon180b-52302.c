//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define SMTP_PORT 25
#define FROM_EMAIL "sender@example.com"
#define TO_EMAIL "recipient@example.com"
#define SUBJECT "Test Email"
#define MESSAGE "This is a test email sent from a C program."

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int n;
    time_t now = time(NULL);
    char timestamp[20];
    strftime(timestamp, 20, "%d-%m-%Y %H:%M:%S", localtime(&now));

    printf("Starting SMTP client...\n");

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket.\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, "smtp.example.com", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server.\n");
        return 2;
    }

    printf("Connected to server.\n");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        n = read(sockfd, buffer, BUFFER_SIZE);
        if (n <= 0) {
            printf("Disconnected from server.\n");
            break;
        }
        printf("Server response: %s", buffer);
    }

    close(sockfd);
    return 0;
}