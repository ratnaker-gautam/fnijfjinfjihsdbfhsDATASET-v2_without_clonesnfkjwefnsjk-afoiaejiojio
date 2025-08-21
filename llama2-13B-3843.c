//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char *host;
};

void scan_ports(int s, struct port_info *ports) {
    char buffer[1024];
    socklen_t addrlen = sizeof(struct sockaddr_in);
    struct sockaddr_in *sin = (struct sockaddr_in *)buffer;
    int i, j;

    for (i = 0; i < PORT_RANGE; i++) {
        sin->sin_family = AF_INET;
        sin->sin_port = htons(i);
        if (connect(s, (struct sockaddr *)sin, sizeof(struct sockaddr_in)) < 0) {
            continue;
        }

        printf("Connected to port %d on %s\n", i, inet_ntoa(sin->sin_addr));

        // Perform some magic here! 🧙‍♂️
        // (Just kidding, don't actually do this in a real-world port scanner!)
        for (j = 0; j < 10; j++) {
            char random_char = 'A' + (rand() % 26);
            printf("%c%d", random_char, i);
        }

        close(s);
    }
}

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) {
        perror("socket creation failed");
        exit(1);
    }

    struct port_info ports[10];
    for (int i = 0; i < 10; i++) {
        ports[i].port = i + 1;
        ports[i].host = "127.0.0.1";
    }

    scan_ports(s, ports);

    close(s);
    return 0;
}