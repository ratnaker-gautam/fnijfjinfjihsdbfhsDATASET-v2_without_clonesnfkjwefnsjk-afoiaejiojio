//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONNECTIONS 1024

typedef struct {
    unsigned long local_addr;
    unsigned long remote_addr;
    unsigned int  state;
} TcpConnection;

const char *get_state_name(int state) {
    switch (state) {
        case 1: return "ESTABLISHED";
        case 2: return "SYN_SENT";
        case 3: return "SYN_RECV";
        case 4: return "FIN_WAIT1";
        case 5: return "FIN_WAIT2";
        case 6: return "TIME_WAIT";
        case 7: return "CLOSE";
        case 8: return "CLOSE_WAIT";
        case 9: return "LAST_ACK";
        case 10: return "LISTEN";
        case 11: return "CLOSING";
        default: return "UNKNOWN";
    }
}

void print_connection(TcpConnection *conn) {
    char local_ip[16], remote_ip[16];
    unsigned short local_port, remote_port;

    // Convert addresses
    sprintf(local_ip, "%lu", conn->local_addr);
    sprintf(remote_ip, "%lu", conn->remote_addr);

    local_port = (conn->local_addr >> 16) & 0xFFFF;
    remote_port = (conn->remote_addr >> 16) & 0xFFFF;

    // Print connection info
    printf("Local: %s:%d \tRemote: %s:%d \tState: %s\n",
           local_ip, local_port, remote_ip, remote_port,
           get_state_name(conn->state));
}

int read_tcp_connections(TcpConnection *connections) {
    FILE *fp;
    char line[256];
    int count = 0;

    // Open the /proc/net/tcp file
    fp = fopen("/proc/net/tcp", "r");
    if (fp == NULL) {
        perror("Failed to open /proc/net/tcp");
        return -1;
    }

    // Skip the header line
    fgets(line, sizeof(line), fp);

    // Read the TCP connections
    while (fgets(line, sizeof(line), fp) && count < MAX_CONNECTIONS) {
        unsigned long local_addr;
        unsigned long remote_addr;
        unsigned int state;

        // Parse the line
        sscanf(line, "%*d: %lx:%*x %lx:%*x %x", &local_addr, &remote_addr, &state);

        connections[count].local_addr = local_addr;
        connections[count].remote_addr = remote_addr;
        connections[count].state = state;

        count++;
    }

    fclose(fp);
    return count;
}

int main() {
    TcpConnection connections[MAX_CONNECTIONS];
    int connection_count;

    // Read TCP connections
    connection_count = read_tcp_connections(connections);
    if (connection_count < 0) {
        return EXIT_FAILURE;
    }

    // Print connections
    printf("Active TCP Connections:\n");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < connection_count; i++) {
        print_connection(&connections[i]);
    }

    return EXIT_SUCCESS;
}