//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan, starting from 1024
#define MAX_HOSTNAME_LEN 50 // maximum length of hostname

struct host_info {
    int port; // port number
    char hostname[MAX_HOSTNAME_LEN]; // hostname of the target machine
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <target_ip_address>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 2;
    }

    struct host_info *host_info_arr = (struct host_info *)calloc(PORT_RANGE, sizeof(struct host_info));
    if (host_info_arr == NULL) {
        perror("calloc() failed");
        close(sock);
        return 3;
    }

    // set the target IP address and port range
    char *target_ip = argv[1];
    int port_start = 1024;
    int port_end = PORT_RANGE;

    // loop through the port range and perform the scan
    for (int i = port_start; i < port_end; i++) {
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(i);
        inet_pton(AF_INET, target_ip, &server_addr.sin_addr);

        // create a socket and connect to the target host
        int conn = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
        if (conn < 0) {
            perror("connect() failed");
            continue;
        }

        // send a SYN packet to the target host to initiate the connection
        send(sock, "SYN", 3, 0);

        // wait for the target host to respond with a SYN-ACK packet
        char buffer[1024];
        recv(sock, buffer, 1024, 0);

        // extract the port number and hostname from the SYN-ACK packet
        struct sockaddr_in *server_addr_ptr = (struct sockaddr_in *)&server_addr;
        int port = ntohs(server_addr_ptr->sin_port);
        char *hostname = inet_ntoa(server_addr_ptr->sin_addr);

        // store the port and hostname in the host_info array
        host_info_arr[i].port = port;
        strcpy(host_info_arr[i].hostname, hostname);

        // close the socket and move on to the next port
        close(sock);
    }

    // print the scan results
    for (int i = 0; i < PORT_RANGE; i++) {
        printf("%d: %s\n", host_info_arr[i].port, host_info_arr[i].hostname);
    }

    // free the host_info array
    free(host_info_arr);

    return 0;
}