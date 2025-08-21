//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_LEN 1024

int main() {
    int s, new_s, valread;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;

    char buffer[BUF_LEN] = "Wherefore art thou, Server?";

    if ((s = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(s, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(s, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        client_addr_len = sizeof(client_addr);

        if ((new_s = accept(s, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        valread = read(new_s, buffer, BUF_LEN);
        if (valread < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        printf("%s: %s\n", inet_ntoa(client_addr.sin_addr), buffer);

        send(new_s, "O Romeo, Romeo! Wherefore art thou Romeo?", BUF_LEN, 0);

        close(new_s);
    }

    return 0;
}