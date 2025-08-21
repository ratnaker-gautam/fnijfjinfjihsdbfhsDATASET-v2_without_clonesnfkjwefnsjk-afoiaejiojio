//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER "pop3.example.com"
#define USER "your_email@example.com"
#define PASS "your_password"

void love_utility(char *message) {
    printf("Dear beloved,\n");
    printf("Your heartfelt message is:\n");
    printf("%s\n", message);
    printf("With love,\n");
    printf("Your faithful POP3 Client\n\n");
}

void connect_to_server(int *sock, struct sockaddr_in *server_addr) {
    *sock = socket(AF_INET, SOCK_STREAM, 0);
    if (*sock < 0) {
        perror("Love is lost, could not create socket\n");
        exit(EXIT_FAILURE);
    }

    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(110);
    server_addr->sin_addr.s_addr = inet_addr(SERVER);

    if (connect(*sock, (struct sockaddr *)server_addr, sizeof(*server_addr)) < 0) {
        perror("Our hearts cry, could not connect to the server\n");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    recv(*sock, buffer, sizeof(buffer), 0);
    love_utility(buffer);
}

void login_to_pop3(int sock) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", USER);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    love_utility(buffer);
    
    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", PASS);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    love_utility(buffer);
}

void fetch_emails(int sock) {
    char buffer[1024];
    send(sock, "LIST\r\n", strlen("LIST\r\n"), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    love_utility(buffer);

    // Simulate fetching email
    snprintf(buffer, sizeof(buffer), "RETR 1\r\n");
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    love_utility(buffer);
}

void close_connection(int sock) {
    char buffer[1024];
    send(sock, "QUIT\r\n", strlen("QUIT\r\n"), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    love_utility(buffer);
    close(sock);
}

int main() {
    int sock;
    struct sockaddr_in server_addr;

    love_utility("Starting my journey to fetch your sweet words.");
    connect_to_server(&sock, &server_addr);
    login_to_pop3(sock);
    fetch_emails(sock);
    close_connection(sock);

    love_utility("Farewell, until we connect again.");
    return 0;
}