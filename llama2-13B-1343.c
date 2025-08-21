//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define MAX_HOSTNAME_LEN 1024 // maximum length of hostname
#define MAX_PORTS 1024      // maximum number of ports to scan

struct host_info {
    char hostname[MAX_HOSTNAME_LEN]; // hostname of the target machine
    int port;                        // port number of the target machine
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0); // create a socket
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // set up the address structure
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(0); // any port
    address.sin_addr.s_addr = INADDR_ANY; // any address

    // bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    // loop through the range of ports and scan for open ports
    for (int port = 1; port < PORT_RANGE; port++) {
        struct host_info host;
        host.port = port;
        host.hostname[0] = '\0'; // initialize hostname to empty string

        // connect to the target machine on the current port
        if (connect(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
            perror("connecting failed");
            continue;
        }

        // send a SYN packet to the target machine
        int packet_len = send(sock, "SYN", 3, 0);
        if (packet_len < 0) {
            perror("sending failed");
            close(sock);
            continue;
        }

        // receive a RST packet from the target machine
        char buffer[1024];
        packet_len = recv(sock, buffer, 1024, 0);
        if (packet_len < 0) {
            perror("receiving failed");
            close(sock);
            continue;
        }

        // check if the RST packet contains the correct port number
        if (strstr(buffer, "RST,PSH,ack,") == NULL) {
            printf("Port %d is open on %s\n", port, host.hostname);
            host.hostname[0] = '\0'; // reset hostname
        }

        // close the connection
        close(sock);
    }

    // clean up
    close(sock);
    return 0;
}