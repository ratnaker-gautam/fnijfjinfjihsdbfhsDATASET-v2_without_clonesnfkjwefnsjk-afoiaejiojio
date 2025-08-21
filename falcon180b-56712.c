//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <sys/timeb.h>
#include <stdbool.h>

#define BUFFER_SIZE 1024
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main(int argc, char *argv[]) {
    int sock, port = 110;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];

    if (argc!= 3) {
        printf("Usage: %s <server_address> <port>\n", argv[0]);
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    inet_pton(AF_INET, argv[1], &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to server\n");
    send(sock, USERNAME, strlen(USERNAME), 0);
    send(sock, PASSWORD, strlen(PASSWORD), 0);
    send(sock, "\r\n", 2, 0);

    while (true) {
        int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Disconnected from server\n");
            close(sock);
            return 0;
        }

        char *line = strtok(buffer, "\r\n");
        while (line!= NULL) {
            printf("%s", line);
            line = strtok(NULL, "\r\n");
        }
    }

    return 0;
}