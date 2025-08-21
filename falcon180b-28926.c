//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char *username = "anonymous";
    char *password = "anonymous@example.com";

    if (argc < 3) {
        fprintf(stderr, "Usage: %s <server> <file>\n", argv[0]);
        exit(1);
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    fprintf(stdout, "Connected to %s\n", argv[1]);

    snprintf(buffer, BUFFER_SIZE, "USER %s\r\n", username);
    send(sock, buffer, strlen(buffer), 0);

    snprintf(buffer, BUFFER_SIZE, "PASS %s\r\n", password);
    send(sock, buffer, strlen(buffer), 0);

    snprintf(buffer, BUFFER_SIZE, "TYPE I\r\n");
    send(sock, buffer, strlen(buffer), 0);

    snprintf(buffer, BUFFER_SIZE, "RETR %s\r\n", argv[2]);
    send(sock, buffer, strlen(buffer), 0);

    FILE *file;
    file = fopen(argv[2], "wb");
    if (file == NULL) {
        perror("fopen");
        exit(1);
    }

    char ch;
    while ((ch = fgetc(stdin))!= '\n') {
        fwrite(&ch, 1, 1, file);
    }

    fprintf(stdout, "Download complete.\n");

    fclose(file);

    close(sock);

    return 0;
}