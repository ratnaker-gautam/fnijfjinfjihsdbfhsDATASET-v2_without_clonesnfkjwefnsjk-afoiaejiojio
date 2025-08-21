//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAX_LENGTH 512

typedef struct {
    char *email;
    char *password;
} user_info;

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    char buff[MAX_LENGTH];
    printf("Enter email: ");
    fgets(buff, MAX_LENGTH, stdin);
    printf("Enter password: ");
    fgets(buff, MAX_LENGTH, stdin);

    user_info user;
    user.email = buff;
    user.password = buff;

    send(sock, "USER username\r\n", 9, 0);
    send(sock, "PASS password\r\n", 9, 0);

    char line[MAX_LENGTH];
    while (recv(sock, line, MAX_LENGTH, 0) > 0) {
        printf("%s", line);
    }

    close(sock);
    return 0;
}