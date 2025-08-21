//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: calm
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to send an email
void send_email(char* to, char* from, char* subject, char* body) {
    struct sockaddr_in server_address;
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Error creating socket");
        return;
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(25); // Default port for SMTP
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost

    int connect_result = connect(socket_fd, (struct sockaddr*)&server_address, sizeof(server_address));
    if (connect_result == -1) {
        perror("Error connecting");
        return;
    }

    char command[100] = "HELO MySMTPClient\r\n";
    write(socket_fd, command, strlen(command));

    command[0] = 'M';
    strcat(command, "MAIL FROM: ");
    strcat(command, from);
    strcat(command, "\r\n");
    write(socket_fd, command, strlen(command));

    command[0] = 'R';
    strcat(command, "RCPT TO: ");
    strcat(command, to);
    strcat(command, "\r\n");
    write(socket_fd, command, strlen(command));

    command[0] = 'D';
    strcat(command, "DATA\r\n");
    write(socket_fd, command, strlen(command));

    command[0] = 'A';
    strcat(command, "Subject: ");
    strcat(command, subject);
    strcat(command, "\r\n");
    write(socket_fd, command, strlen(command));

    command[0] = 'T';
    strcat(command, "To: ");
    strcat(command, to);
    strcat(command, "\r\n");
    write(socket_fd, command, strlen(command));

    command[0] = 'B';
    strcat(command, "Subject: ");
    strcat(command, subject);
    strcat(command, "\r\n");
    write(socket_fd, command, strlen(command));

    command[0] = 'T';
    strcat(command, "To: ");
    strcat(command, to);
    strcat(command, "\r\n");
    write(socket_fd, command, strlen(command));

    command[0] = 'B';
    strcat(command, "Content-Type: text/plain\r\n");
    strcat(command, "Content-Transfer-Encoding: 7bit\r\n");
    strcat(command, "MIME-Version: 1.0\r\n");
    strcat(command, "Subject: ");
    strcat(command, subject);
    strcat(command, "\r\n");
    strcat(command, body);
    strcat(command, "\r\n.\r\n");
    write(socket_fd, command, strlen(command));

    command[0] = 'Q';
    strcat(command, ".");
    write(socket_fd, command, strlen(command));

    close(socket_fd);
}

int main() {
    char* to = "recipient@example.com";
    char* from = "sender@example.com";
    char* subject = "Test Email";
    char* body = "This is a test email";

    send_email(to, from, subject, body);
    return 0;
}