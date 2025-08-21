//Code Llama-13B DATASET v1.0 Category: Email Client ; Style: genius
// Email Client Program in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 25
#define MAX_MSG_LEN 1024

struct email {
    char from[128];
    char to[128];
    char subject[128];
    char body[1024];
};

int main() {
    int sock;
    struct sockaddr_in server;
    struct email msg;

    // create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // setup server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "smtp.gmail.com", &server.sin_addr);

    // connect to server
    connect(sock, (struct sockaddr *)&server, sizeof(server));

    // send email
    send(sock, "HELO\n", 5, 0);
    send(sock, "MAIL FROM: <your_email@gmail.com>\n", 27, 0);
    send(sock, "RCPT TO: <recipient_email@gmail.com>\n", 28, 0);
    send(sock, "DATA\n", 5, 0);
    send(sock, "From: <your_email@gmail.com>\n", 22, 0);
    send(sock, "To: <recipient_email@gmail.com>\n", 23, 0);
    send(sock, "Subject: Hello from C\n", 21, 0);
    send(sock, "Hello from C\n", 12, 0);
    send(sock, ".\n", 2, 0);
    send(sock, "QUIT\n", 5, 0);

    // close socket
    close(sock);

    return 0;
}