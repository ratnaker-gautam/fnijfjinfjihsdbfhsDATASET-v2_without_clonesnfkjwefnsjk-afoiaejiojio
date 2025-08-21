//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    // Connect to the SMTP server
    int socket_fd, portno;
    struct sockaddr_in serv_addr;
    char* hostname = "smtp.example.com";
    portno = 25;

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    if (inet_pton(AF_INET, hostname, &serv_addr.sin_addr) <= 0) {
        perror("inet_pton failed");
        exit(EXIT_FAILURE);
    }

    if (connect(socket_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send the email
    char command[] = "HELO mydomain\r\n";
    char message[] = "To: recipient@example.com\r\nSubject: Medieval Email\r\n\r\nGreetings, fellow knights!\n\nThis is a medieval email from the realm of Castlevania.\r\n\r\nSincerely,\r\nYour humble servant";
    if (send(socket_fd, command, strlen(command), 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }
    if (send(socket_fd, message, strlen(message), 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(socket_fd);
    return 0;
}