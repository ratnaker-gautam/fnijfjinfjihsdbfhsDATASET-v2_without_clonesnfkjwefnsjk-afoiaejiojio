//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(1);
}

void send_command(int sockfd, const char *command) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2); // POP3 protocol expects CRLF
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    int recv_len;

    while ((recv_len = read(sockfd, buffer, BUFFER_SIZE - 1)) > 0) {
        buffer[recv_len] = '\0';
        printf("%s", buffer);
        if (strstr(buffer, "+OK") != NULL || strstr(buffer, "-ERR") != NULL) {
            break;
        }
    }
}

void list_emails(int sockfd) {
    send_command(sockfd, "LIST");
    receive_response(sockfd);
}

void retrieve_email(int sockfd, int email_number) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "RETR %d", email_number);
    send_command(sockfd, command);
    receive_response(sockfd);
}

void authenticate(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sockfd, command);
    receive_response(sockfd);

    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sockfd, command);
    receive_response(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server_ip> <username> <password>\n", argv[0]);
        return 1;
    }

    char *server_ip = argv[1];
    char *username = argv[2];
    char *password = argv[3];
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error_handling("Socket creation failed");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        error_handling("Invalid address/ Address not supported");
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Connection failed");
    }

    receive_response(sockfd); // Get server greeting

    authenticate(sockfd, username, password);
    list_emails(sockfd);

    int email_number;
    printf("Enter the email number to read: ");
    scanf("%d", &email_number);
    retrieve_email(sockfd, email_number);

    send_command(sockfd, "QUIT");
    receive_response(sockfd);

    close(sockfd);
    return 0;
}