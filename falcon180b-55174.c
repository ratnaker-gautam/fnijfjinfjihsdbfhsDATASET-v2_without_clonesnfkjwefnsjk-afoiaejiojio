//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

void err(char *str) {
    perror(str);
    exit(0);
}

int main() {
    int sd, fd, len, i, maxsd = 0;
    char buff[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char *message = "Welcome to the Baker Street Irregulars!\n";
    time_t ticks;

    // Create socket
    if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        err("socket failed");

    // Set options on the socket
    if (setsockopt(sd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
        err("setsockopt");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(sd, (SA *)&serv_addr, sizeof(serv_addr)) < 0)
        err("bind failed");

    // Listen for incoming connections
    if (listen(sd, 3) < 0)
        err("listen");

    printf("Sherlock Holmes is listening on port %d\n", PORT);

    while (1) {
        // Accept a connection
        if ((fd = accept(sd, (SA *)NULL, NULL)) < 0)
            err("accept");

        if (fd > maxsd)
            maxsd = fd;

        printf("Connection from Watson at %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Send a message to the client
        send(fd, message, strlen(message), 0);

        // Close the socket
        close(fd);
    }

    return 0;
}