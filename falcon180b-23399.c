//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>

#define SERVER "pop3.example.com"
#define PORT 110
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[1024];
    char username[50] = USERNAME;
    char password[50] = PASSWORD;
    char response[1024];
    int bytes_sent, bytes_received;
    int status;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    send(sock, username, strlen(username), 0);
    send(sock, password, strlen(password), 0);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        bytes_received = recv(sock, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Server response: %s", buffer);

        if (strstr(buffer, "OK")!= NULL) {
            printf("Login successful\n");
            break;
        }
    }

    while (1) {
        printf("Enter command: ");
        memset(buffer, 0, sizeof(buffer));
        fgets(buffer, sizeof(buffer), stdin);

        bytes_sent = send(sock, buffer, strlen(buffer), 0);
        if (bytes_sent <= 0) {
            printf("Error sending data\n");
            exit(1);
        }

        memset(response, 0, sizeof(response));
        bytes_received = recv(sock, response, sizeof(response), 0);
        if (bytes_received <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Server response: %s", response);

        if (strstr(response, "OK") == NULL) {
            printf("Error: %s\n", response);
        }
    }

    close(sock);
    return 0;
}