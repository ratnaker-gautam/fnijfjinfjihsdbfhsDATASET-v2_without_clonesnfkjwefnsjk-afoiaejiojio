//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <IP address or hostname>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // default port for HTTP

    // parse the IP address or hostname from the command line argument
    char *ip_str = argv[1];
    if (inet_pton(AF_INET, ip_str, &server_addr.sin_addr) <= 0) {
        perror("invalid IP address or hostname");
        return 1;
    }

    // create a list of potential ports to scan
    int ports[PORT_RANGE];
    for (int i = 0; i < PORT_RANGE; i++) {
        ports[i] = htons(i + 1); // start at port 1 and scan up to PORT_RANGE
    }

    // send SYN packets to each potential port and wait for responses
    struct timeval tv;
    tv.tv_sec = 2; // send packet and wait for 2 seconds
    tv.tv_usec = 0;
    for (int i = 0; i < PORT_RANGE; i++) {
        if (send_syn_packet(sock, ports[i]) < 0) {
            perror("send_syn_packet() failed");
            return 1;
        }
        if (select(sock + 1, NULL, NULL, NULL, &tv) < 0) {
            perror("select() failed");
            return 1;
        }
    }

    // process the responses and print the open ports
    for (int i = 0; i < PORT_RANGE; i++) {
        if (recv_packet(sock, &server_addr, ports[i]) > 0) {
            printf("Port %d is open on %s\n", ntohs(ports[i]), inet_ntoa(server_addr.sin_addr));
        }
    }

    close(sock);
    return 0;
}

// send a SYN packet to a given port and wait for a response
int send_syn_packet(int sock, int port) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    int packet_len = sizeof(struct sockaddr_in) + sizeof(int);
    char *packet = malloc(packet_len);
    if (packet == NULL) {
        perror("malloc() failed");
        return -1;
    }

    struct sockaddr_in *server_ptr = (struct sockaddr_in *)packet;
    *server_ptr = server_addr;
    *(int *)(server_ptr + 1) = htons(port);

    if (sendto(sock, packet, packet_len, 0, (struct sockaddr *)server_ptr, sizeof(server_addr)) < 0) {
        perror("sendto() failed");
        free(packet);
        return -1;
    }

    free(packet);
    return 0;
}

// receive a response to a SYN packet and print the port number
int recv_packet(int sock, struct sockaddr_in *server_addr, int port) {
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    char buffer[1024];

    if (recvfrom(sock, buffer, 1024, 0, (struct sockaddr *)&client_addr, &client_addr_len) < 0) {
        perror("recvfrom() failed");
        return -1;
    }

    if (ntohs(client_addr.sin_port) == port) {
        printf("Port %d is open on %s\n", ntohs(client_addr.sin_port), inet_ntoa(client_addr.sin_addr));
        return 1;
    }

    return 0;
}