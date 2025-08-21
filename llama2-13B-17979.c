//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan (1024-65535)
#define MAX_HOST_LENGTH 64 // maximum length of hostname

int main(int argc, char *argv[]) {
    int sock = 0; // socket
    struct sockaddr_in serv_addr; // server address
    struct hostent *host; // host entry
    char buffer[1024]; // buffer for reading and writing
    int port = 0; // current port being scanned
    int status = 0; // status of the scan

    // check if there are any command line arguments
    if (argc < 2) {
        printf("Usage: %s <host_name>\n", argv[0]);
        return 1;
    }

    // create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 2;
    }

    // set up the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT_RANGE); // random port between 1024 and 65535
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr); // loopback address

    // connect to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect() failed");
        return 3;
    }

    // read the hostname from the command line
    host = gethostbyname(argv[1]);
    if (host == NULL) {
        perror("gethostbyname() failed");
        return 4;
    }

    // loop through the range of ports and scan each one
    for (port = PORT_RANGE; port < 65535; port++) {
        // construct the server address for the current port
        serv_addr.sin_port = htons(port);

        // send a SYN packet to the server
        if (send(sock, "SYN", 3, 0) < 0) {
            perror("send() failed");
            continue;
        }

        // wait for a response (i.e., a SYN-ACK packet)
        if (recv(sock, buffer, 1024, 0) < 0) {
            perror("recv() failed");
            continue;
        }

        // check if the response is a SYN-ACK packet
        if (buffer[0] != 'S' || buffer[1] != 'Y' || buffer[2] != 'N' || buffer[3] != 'A' || buffer[4] != 'K') {
            printf("Invalid response from port %d\n", port);
            continue;
        }

        // print the open port and its IP address
        printf("Open port %d found on %s\n", port, inet_ntoa(serv_addr.sin_addr));

        // close the socket and continue to the next port
        close(sock);
        sock = 0;
    }

    // close the socket and exit
    close(sock);
    return 0;
}