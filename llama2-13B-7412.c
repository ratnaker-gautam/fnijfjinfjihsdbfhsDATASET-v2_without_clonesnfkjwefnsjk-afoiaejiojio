//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define PORT 25
#define MAX_MESSAGE_LENGTH 512

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

void connect_to_server(int sock);
void send_email(int sock, struct email *email);
void receive_email(int sock);
void close_connection(int sock);

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct email email;
    email.from = "john@example.com";
    email.to = "jane@example.com";
    email.subject = "Hello from John";
    email.message = "This is my first email";

    connect_to_server(sock);
    send_email(sock, &email);
    receive_email(sock);
    close_connection(sock);

    return 0;
}

void connect_to_server(int sock) {
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("connect failed");
        exit(1);
    }
}

void send_email(int sock, struct email *email) {
    char message[MAX_MESSAGE_LENGTH];
    strcpy(message, email->subject);
    strcat(message, ": ");
    strcat(message, email->message);

    send(sock, message, strlen(message), 0);
}

void receive_email(int sock) {
    char buffer[MAX_MESSAGE_LENGTH];
    recv(sock, buffer, MAX_MESSAGE_LENGTH, 0);
    printf("%s\n", buffer);
}

void close_connection(int sock) {
    close(sock);
}