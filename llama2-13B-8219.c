//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define HOST_LIST "192.168.1.100 192.168.1.200" // list of hosts to scan

int main(int argc, char *argv[]) {
    int sock = 0;
    struct sockaddr_in server_addr;
    struct hostent *host;
    char buffer[256];

    // init socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // set address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // default port 80
    if (inet_pton(AF_INET, HOST_LIST, &server_addr.sin_addr) <= 0) {
        perror("inet_pton failed");
        exit(1);
    }

    // connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // send telnet command
    send(sock, "GET / HTTP/1.1\r\nHost: ", 256, 0);

    // receive response
    recv(sock, buffer, 256, 0);

    // print response
    printf("Received response: %s\n", buffer);

    // close socket
    close(sock);

    // scan ports
    for (int i = 1; i <= PORT_RANGE; i++) {
        // construct address and port
        server_addr.sin_port = htons(i);
        inet_pton(AF_INET, HOST_LIST, &server_addr.sin_addr);

        // connect to server
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket failed");
            continue;
        }

        // send telnet command
        send(sock, "GET / HTTP/1.1\r\nHost: ", 256, 0);

        // receive response
        recv(sock, buffer, 256, 0);

        // print response
        printf("Port %d: %s\n", i, buffer);

        // close socket
        close(sock);
    }

    return 0;
}