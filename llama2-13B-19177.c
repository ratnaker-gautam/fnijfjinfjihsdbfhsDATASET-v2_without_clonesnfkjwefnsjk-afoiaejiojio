//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan

int main() {
    int sockets[PORT_RANGE]; // our socket army! 😎
    struct sockaddr_in server_addr; // server address
    socklen_t server_len = sizeof(server_addr); // length of server address
    char buffer[1024]; // buffer for incoming data

    // create our socket army! 💪🏽
    for (int i = 0; i < PORT_RANGE; i++) {
        sockets[i] = socket(AF_INET, SOCK_STREAM, 0);
        if (sockets[i] < 0) {
            perror("Socket creation failed");
            exit(EXIT_FAILURE);
        }
    }

    // set up our port scanning function! 🔍
    for (int i = 0; i < PORT_RANGE; i++) {
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(i + 1); // start from port 1
        server_addr.sin_addr.s_addr = INADDR_ANY; // any address

        if (connect(sockets[i], (struct sockaddr *)&server_addr, server_len) < 0) {
            perror("Connect failed");
            exit(EXIT_FAILURE);
        }

        // do some cool stuff here! 🤔
        printf("Scanning port %d...\n", i + 1);
        recv(sockets[i], buffer, 1024, 0);
        printf("Received data: %s\n", buffer);

        // close the socket and move on to the next one! 💥
        close(sockets[i]);
    }

    // clean up our socket army! 🧹
    for (int i = 0; i < PORT_RANGE; i++) {
        close(sockets[i]);
    }

    return 0;
}