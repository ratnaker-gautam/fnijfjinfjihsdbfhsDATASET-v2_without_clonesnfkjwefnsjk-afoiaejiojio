//MISTRAL-7B DATASET v1.0 Category: Building a SMTP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_PORT 25
#define BUFFER_SIZE 1024

typedef struct {
    char to[256];
    char subject[256];
    char body[1024];
} Email;

typedef struct {
    int code;
    char message[256];
} Response;

void send_command(int socket_fd, const char *command) {
    write(socket_fd, command, strlen(command));
    write(socket_fd, "\r\n", 2);
}

int receive_response(int socket_fd, Response *response) {
    int bytes_received = recv(socket_fd, response, sizeof(Response), 0);
    if (bytes_received > 0) {
        response->code = *(int *)response;
        strncpy(response->message, response + sizeof(int), sizeof(response->message) - 1);
        response->message[sizeof(response->message) - 1] = '\0';
        return 1;
    }
    return 0;
}

void send_email(int socket_fd, Email *email) {
    char header[512];
    char data[1024];

    // HELO command
    send_command(socket_fd, "HELO localhost");

    // MAIL FROM command
    sprintf(header, "MAIL FROM:<%s>", email->to);
    send_command(socket_fd, header);

    // RCPT TO command
    sprintf(header, "RCPT TO:<%s>", email->to);
    send_command(socket_fd, header);

    // DATA command
    send_command(socket_fd, "DATA");

    // Email headers
    sprintf(header, "From: <%s>\r\nTo: <%s>\r\nSubject: %s\r\n\r\n", "sender@example.com", email->to, email->subject);
    write(socket_fd, header, strlen(header));

    // Email body
    sprintf(data, "%s\r\n.\r\n", email->body);
    write(socket_fd, data, strlen(data));

    // Quit command
    send_command(socket_fd, "QUIT");
}

int main() {
    int socket_fd;
    struct sockaddr_in server_addr;

    // Create socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "localhost", &server_addr.sin_addr);

    // Connect to server
    connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    Email email = {
        .to = "recipient@example.com",
        .subject = "Hello World",
        .body = "This is a test email."
    };

    send_email(socket_fd, &email);

    close(socket_fd);
    return 0;
}