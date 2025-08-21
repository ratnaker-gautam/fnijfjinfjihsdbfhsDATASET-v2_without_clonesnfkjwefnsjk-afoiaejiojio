//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <openssl/ssl.h>

// Function to establish a connection to the SMTP server
int connect_to_smtp_server(char* server_name, int port) {
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Error creating socket");
        return -1;
    }

    // Create an address structure for the SMTP server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(server_name);

    if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error connecting to SMTP server");
        return -1;
    }

    return socket_fd;
}

// Function to send an email message
int send_email_message(int socket_fd, char* from, char* to, char* subject, char* message) {
    if (send(socket_fd, from, strlen(from), 0) == -1) {
        perror("Error sending from");
        return -1;
    }

    if (send(socket_fd, to, strlen(to), 0) == -1) {
        perror("Error sending to");
        return -1;
    }

    if (send(socket_fd, subject, strlen(subject), 0) == -1) {
        perror("Error sending subject");
        return -1;
    }

    if (send(socket_fd, message, strlen(message), 0) == -1) {
        perror("Error sending message");
        return -1;
    }

    if (send(socket_fd, "\r\n.", 2, 0) == -1) {
        perror("Error sending end of message");
        return -1;
    }

    return 0;
}

// Function to receive an email message
int receive_email_message(int socket_fd, char* subject, char* message) {
    int num_bytes_read;
    char buffer[1024];

    while (1) {
        num_bytes_read = recv(socket_fd, buffer, sizeof(buffer), 0);
        if (num_bytes_read == -1) {
            perror("Error receiving message");
            return -1;
        }

        if (num_bytes_read == 0) {
            break;
        }

        // Check if the received data is the end of the message
        if (strstr(buffer, "\r\n.\r\n")!= NULL) {
            break;
        }

        // Otherwise, append the received data to the buffer
        strcat(buffer, "\r\n");
        strcat(buffer, buffer + strlen(buffer));
        strcat(buffer, "\r\n");
        strcat(buffer, buffer + strlen(buffer));
    }

    strcpy(subject, buffer);
    strcpy(message, buffer + strlen(buffer) + 2);

    return 0;
}

// Main function to send and receive email messages
int main() {
    char server_name[] = "smtp.gmail.com";
    int port = 587;
    char from[] = "from@example.com";
    char to[] = "to@example.com";
    char subject[] = "Subject";
    char message[] = "Message";

    int socket_fd = connect_to_smtp_server(server_name, port);
    if (socket_fd == -1) {
        printf("Error connecting to SMTP server\n");
        return 1;
    }

    if (send_email_message(socket_fd, from, to, subject, message) == -1) {
        printf("Error sending email message\n");
        return 1;
    }

    char buffer[1024];
    int num_bytes_read;
    while (1) {
        num_bytes_read = recv(socket_fd, buffer, sizeof(buffer), 0);
        if (num_bytes_read == -1) {
            perror("Error receiving email message");
            return 1;
        }

        if (num_bytes_read == 0) {
            break;
        }

        // Print the received email message
        printf("%s\n", buffer);
    }

    if (receive_email_message(socket_fd, subject, message) == -1) {
        printf("Error receiving email message\n");
        return 1;
    }

    printf("Received email message: %s\n", message);

    return 0;
}