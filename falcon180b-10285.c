//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>
#include <sys/time.h>

#define PORT 25
#define MAX_LINE 1024
#define TIMEOUT 5

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[MAX_LINE];
    char response[MAX_LINE];
    int bytes_sent, bytes_received;
    int opt;
    struct timeval timeout;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("smtp.gmail.com");

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to %s\n", inet_ntoa(server.sin_addr));

    while (1) {
        printf("Enter command: ");
        fgets(buffer, MAX_LINE, stdin);
        buffer[strcspn(buffer, "\r\n")] = '\0';

        bytes_sent = send(sock, buffer, strlen(buffer), 0);
        if (bytes_sent == -1) {
            printf("Error sending command\n");
            exit(1);
        }

        memset(response, 0, MAX_LINE);
        bytes_received = recv(sock, response, MAX_LINE, 0);
        if (bytes_received == -1) {
            printf("Error receiving response\n");
            exit(1);
        }

        printf("Response: %s", response);

        if (strstr(response, "220") == NULL) {
            printf("Disconnected from server\n");
            break;
        }
    }

    close(sock);
    return 0;
}