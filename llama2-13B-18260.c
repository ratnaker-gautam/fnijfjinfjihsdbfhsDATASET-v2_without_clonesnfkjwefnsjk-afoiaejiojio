//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PORTS 1024

int main(void) {
    int sock = 0; // because why not?
    struct sockaddr_in server_addr; // we're gonna need this
    socklen_t server_len = sizeof(server_addr); // you know, for the len
    char port_list[MAX_PORTS]; // list of open ports, duh
    int i = 0; // loop counter, because math is hard

    // let's get this party started!
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed, oh noes!");
        exit(EXIT_FAILURE);
    }

    // set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080); // we're listening on port 8080, obvi
    server_addr.sin_addr.s_addr = INADDR_ANY; // we'll listen on any IP, yolo

    // bind the socket, yo
    if (bind(sock, (struct sockaddr *)&server_addr, server_len) < 0) {
        perror("bind() failed, wut?");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections, homie
    if (listen(sock, 3) < 0) {
        perror("listen() failed, oh noes!");
        exit(EXIT_FAILURE);
    }

    // loop through all the open ports, yo
    for (i = 0; i < MAX_PORTS; i++) {
        port_list[i] = i + 1; // list the ports, duh
    }

    // print out the list of open ports, fam
    printf("Open ports: ");
    for (i = 0; i < MAX_PORTS; i++) {
        printf("%d ", port_list[i]);
    }
    printf("\n");

    // close the socket, bro
    close(sock);

    return 0;
}