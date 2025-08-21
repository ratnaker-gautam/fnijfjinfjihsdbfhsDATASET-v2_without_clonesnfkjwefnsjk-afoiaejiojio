//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER "pop.gmail.com"
#define PORT 110
#define USER "your_username"
#define PASS "your_password"

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[1024];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    char* username = USER;
    char* password = PASS;
    char* auth = (char*)malloc(strlen(username) + strlen(password) + 2);
    strcat(auth, username);
    strcat(auth, "\0");
    strcat(auth, password);

    send(sock, auth, strlen(auth), 0);
    recv(sock, buffer, sizeof(buffer), 0);

    char* response = strtok(buffer, "\r\n");
    while (response!= NULL) {
        printf("%s\n", response);
        response = strtok(NULL, "\r\n");
    }

    close(sock);
    return 0;
}