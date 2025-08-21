//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sd, new_sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int len;

    // create socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        printf("socket failed\n");
        exit(0);
    }

    // set server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(12345);

    // bind server address
    if (bind(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(0);
    }

    // listen for connections
    if (listen(sd, 5) < 0) {
        printf("listen failed\n");
        exit(0);
    }

    while (1) {
        // accept connection
        new_sd = accept(sd, (struct sockaddr *)&cli_addr, (socklen_t*)&len);
        if (new_sd < 0) {
            printf("accept failed\n");
            exit(0);
        }

        // receive data
        memset(buffer, 0, sizeof(buffer));
        if ((len = recv(new_sd, buffer, sizeof(buffer), 0)) <= 0) {
            printf("recv failed\n");
            exit(0);
        }

        // send data
        send(new_sd, buffer, len, 0);

        // close connection
        close(new_sd);
    }

    return 0;
}