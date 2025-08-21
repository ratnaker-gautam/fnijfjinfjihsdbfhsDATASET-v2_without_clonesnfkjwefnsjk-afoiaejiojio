//Code Llama-13B DATASET v1.0 Category: Networking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_BUFFER 1024

int main(int argc, char *argv[]) {
    int sock, new_socket;
    struct sockaddr_in address, client_address;
    int c, i, valread;
    struct sockaddr_in serv_addr;
    char buffer[MAX_BUFFER] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == 0) {
        perror("socket failed");
        exit(1);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sock, 3);
    c = sizeof(struct sockaddr_in);

    while(1) {
        new_socket = accept(sock, (struct sockaddr *)&client_address, (socklen_t*)&c);
        if (new_socket < 0) {
            perror("accept failed");
            exit(1);
        }

        valread = read(new_socket, buffer, MAX_BUFFER);
        printf("%s\n", buffer);

        for (i = 0; i < valread; i++) {
            buffer[i] = toupper(buffer[i]);
        }

        send(new_socket, buffer, valread, 0);
        close(new_socket);
    }

    return 0;
}