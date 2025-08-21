//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER "pop.example.com" // Change to your POP3 server
#define USER "your_email@example.com" // Your email for authentication
#define PASS "your_password" // Your password for authentication
#define PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *cmd) {
    write(sockfd, cmd, strlen(cmd));
    write(sockfd, "\r\n", 2);
}

void read_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    int n;
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        n = read(sockfd, buffer, BUFFER_SIZE - 1);
        if(n <= 0) break;
        printf("%s", buffer);
        if (buffer[0] == '.') break; // Getting the end of response
    }
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("Error opening socket");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("123.456.789.012"); // Replace with server IP (adjust as needed)
    
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    read_response(sockfd);

    char user_cmd[BUFFER_SIZE];
    snprintf(user_cmd, sizeof(user_cmd), "USER %s", USER);
    send_command(sockfd, user_cmd);
    read_response(sockfd);

    char pass_cmd[BUFFER_SIZE];
    snprintf(pass_cmd, sizeof(pass_cmd), "PASS %s", PASS);
    send_command(sockfd, pass_cmd);
    read_response(sockfd);

    send_command(sockfd, "LIST");
    read_response(sockfd);

    send_command(sockfd, "QUIT");
    read_response(sockfd);

    close(sockfd);
    return 0;
}