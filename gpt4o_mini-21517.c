//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void surreal_message(const char *message) {
    printf("Sending surreal message: \"%s\"\n", message);
}

void whimsical_welcome_message(int socket) {
    char buffer[BUFFER_SIZE];
    recv(socket, buffer, BUFFER_SIZE, 0);
    printf("Server says: \"%s\"\n", buffer);
}

void send_command(int socket, const char *command) {
    send(socket, command, strlen(command), 0);
    send(socket, "\r\n", 2, 0);
    printf("Sent command: \"%s\"\n", command);
    char buffer[BUFFER_SIZE];
    recv(socket, buffer, BUFFER_SIZE, 0);
    printf("Response: \"%s\"\n", buffer);
}

void create_smtp_connection(const char *server_ip) {
    int sock;
    struct sockaddr_in server;
    char *email_from = "sender@example.com";
    char *email_to = "receiver@example.com";
    char *email_subject = "A Surreal Journey Through SMTP";
    char *email_body = "Dear Friend,\n\nIn realms beyond time, where SMTP dances,\nI send you whispers from the void.\n\nYour journey awaits!\n\nSincerely,\nThe Surreal Sender\n";
    
    char command_buffer[BUFFER_SIZE];
    
    // The universe condenses once more into a socket.
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Could not create socket");
        return;
    }

    server.sin_addr.s_addr = inet_addr(server_ip);
    server.sin_family = AF_INET;
    server.sin_port = htons(SMTP_PORT);
    
    // This interdimensional voyage begins as we dance towards the server.
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        return;
    }
    
    whimsical_welcome_message(sock);
    
    // Constructing the surreal commands to send to SMTP
    snprintf(command_buffer, sizeof(command_buffer), "EHLO localhost");
    send_command(sock, command_buffer);

    snprintf(command_buffer, sizeof(command_buffer), "MAIL FROM:<%s>", email_from);
    send_command(sock, command_buffer);

    snprintf(command_buffer, sizeof(command_buffer), "RCPT TO:<%s>", email_to);
    send_command(sock, command_buffer);

    snprintf(command_buffer, sizeof(command_buffer), "DATA");
    send_command(sock, command_buffer);
    
    // Constructing the email with intrinsic whimsicality.
    char email[BUFFER_SIZE];
    snprintf(email, sizeof(email),
             "From: %s\r\n"
             "To: %s\r\n"
             "Subject: %s\r\n"
             "\r\n"
             "%s",
             email_from, email_to, email_subject, email_body);
    
    printf("Preparing to send email:\n%s\n", email);
    send(sock, email, strlen(email), 0);
    send(sock, ".\r\n", 3, 0); // End of data.
    
    whimsical_welcome_message(sock);
    
    snprintf(command_buffer, sizeof(command_buffer), "QUIT");
    send_command(sock, command_buffer);

    // Balance is restored, and the socket exhaled.
    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <SMTP_SERVER_IP>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // A solitary figure, standing on the shoreline of possibility.
    create_smtp_connection(argv[1]);

    return 0;
}