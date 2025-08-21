//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan, starting from 1024
#define MAX_HOSTNAME_LEN 256 // maximum length of hostname

// structure to store host and port information
struct hostport {
    char *hostname;
    unsigned short port;
};

// function to scan a host and port
void scan_host(struct hostport *hosts, int count, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return;
    }

    // connect to the host and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, hosts[count].hostname, &server_addr.sin_addr);
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        close(sock);
        return;
    }

    // check if the port is open or not
    char buffer[1024];
    int bytes_recv = recv(sock, buffer, 1024, 0);
    if (bytes_recv < 0) {
        perror("recv failed");
        close(sock);
        return;
    }

    // print the result
    if (bytes_recv > 0) {
        printf("Port %hu is open on host %s\n", port, hosts[count].hostname);
    } else {
        printf("Port %hu is closed on host %s\n", port, hosts[count].hostname);
    }

    // close the socket
    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <host> <port_range>\n", argv[0]);
        return 1;
    }

    // initialize the hostport array
    struct hostport *hosts = calloc(argc - 1, sizeof(struct hostport));
    if (!hosts) {
        perror("calloc failed");
        return 1;
    }

    // parse the command line arguments
    int i = 1;
    while (i < argc) {
        hosts[i - 1].hostname = argv[i];
        hosts[i - 1].port = atoi(argv[i + 1]);
        i += 2;
    }

    // scan the hosts and ports
    int count = i - 1;
    for (int j = 0; j < count; j++) {
        scan_host(hosts, j, hosts[j].port);
    }

    // free the hostport array
    free(hosts);

    return 0;
}