//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan (1024-65535)
#define MAX_HOST_LEN 100 // maximum length of hostname

struct host_info {
    int port;
    char host[MAX_HOST_LEN];
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 2;
    }

    struct host_info *host_list = calloc(1, sizeof(struct host_info));
    if (host_list == NULL) {
        perror("calloc() failed");
        close(sock);
        return 3;
    }

    // parse host IP address from command line argument
    char *host_ip = argv[1];
    if (inet_pton(AF_INET, host_ip, &host_list->host) < 0) {
        perror("inet_pton() failed");
        free(host_list);
        close(sock);
        return 4;
    }

    // set up address structure for port scan
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(0); // set port to 0 to listen for any port
    inet_pton(AF_INET, "0.0.0.0", &serv_addr.sin_addr); // set IP address to 0.0.0.0

    // bind socket to any address and port
    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind() failed");
        free(host_list);
        close(sock);
        return 5;
    }

    // listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen() failed");
        free(host_list);
        close(sock);
        return 6;
    }

    // loop through port range and perform port scan
    for (int i = 1; i < PORT_RANGE; i++) {
        struct sockaddr_in client_addr;
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(i);
        inet_pton(AF_INET, host_list->host, &client_addr.sin_addr);

        // connect to client IP and port
        if (connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("connect() failed");
            continue;
        }

        // send echo request and receive response
        char echo_req[] = "ECHO_REQUEST";
        send(sock, echo_req, strlen(echo_req), 0);
        char echo_resp[1024];
        recv(sock, echo_resp, 1024, 0);

        // print results
        printf("Port %d (%s) is open\n", i, echo_resp);
    }

    // close socket and free memory
    close(sock);
    free(host_list);

    return 0;
}