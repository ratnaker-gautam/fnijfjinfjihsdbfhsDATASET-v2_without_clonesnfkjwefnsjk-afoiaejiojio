//MISTRAL-7B DATASET v1.0 Category: Intrusion detection system ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

struct packet {
    unsigned char src[4];
    unsigned char dst[4];
    unsigned short protocol;
    unsigned short length;
    unsigned char data[BUFFER_SIZE];
};

void print_packet(struct packet *pkt) {
    printf("Source IP: %s\n", inet_ntoa(*(struct in_addr *)pkt->src));
    printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr *)pkt->dst));
    printf("Protocol: %s\n", (pkt->protocol == 6 ? "TCP" : "UDP"));
    printf("Length: %d bytes\n", pkt->length);
    printf("Data: ");
    for (int i = 0; i < pkt->length; i++)
        printf("%.2X ", pkt->data[i]);
    printf("\n");
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    struct packet packet_data;

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_DGRAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Forcefully attaching socket to the port 8080
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    printf("Listener on port %d\n", PORT);

    while (1) {
        int n = recvfrom(server_fd, (char *)&packet_data, sizeof(packet_data),
                         0, NULL, NULL);
        if (n < 0) {
            perror("recvfrom failed");
            exit(EXIT_FAILURE);
        }

        // Analyze packet here
        // For the sake of simplicity, we just print it out
        print_packet(&packet_data);
    }

    return 0;
}