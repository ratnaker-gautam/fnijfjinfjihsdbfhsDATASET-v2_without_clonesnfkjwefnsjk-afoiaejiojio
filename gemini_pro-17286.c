//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

// Define the maximum number of hops to traverse
#define MAX_HOPS 10

// Define the maximum size of the buffer for network data
#define MAX_BUFFER_SIZE 1024

// Initialize the adjacency matrix
int adjMatrix[MAX_HOPS][MAX_HOPS];

// Initialize the discovered array
int discovered[MAX_HOPS];

// Initialize the distance array
int distance[MAX_HOPS];

// Function to perform a breadth-first search from the source node
void bfs(int source) {
    // Initialize the queue
    int queue[MAX_HOPS];
    int front = 0;
    int rear = -1;
    
    // Enqueue the source node
    queue[++rear] = source;

    // Mark the source node as discovered
    discovered[source] = 1;

    // Iterate until the queue is empty
    while (front <= rear) {
        // Dequeue the front element of the queue
        int u = queue[front++];

        // Iterate over all the adjacent nodes of u
        for (int v = 0; v < MAX_HOPS; v++) {
            // If there is an edge between u and v and v has not been discovered
            if (adjMatrix[u][v] == 1 && discovered[v] == 0) {
                // Enqueue v
                queue[++rear] = v;

                // Mark v as discovered
                discovered[v] = 1;

                // Set the distance of v to the distance of u + 1
                distance[v] = distance[u] + 1;
            }
        }
    }
}

// Function to print the adjacency matrix
void printAdjacencyMatrix() {
    for (int i = 0; i < MAX_HOPS; i++) {
        for (int j = 0; j < MAX_HOPS; j++) {
            printf("%d ", adjMatrix[i][j]);
        }
        printf("\n");
    }
}

// Function to print the discovered array
void printDiscoveredArray() {
    for (int i = 0; i < MAX_HOPS; i++) {
        printf("%d ", discovered[i]);
    }
    printf("\n");
}

// Function to print the distance array
void printDistanceArray() {
    for (int i = 0; i < MAX_HOPS; i++) {
        printf("%d ", distance[i]);
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the adjacency matrix to all 0s
    for (int i = 0; i < MAX_HOPS; i++) {
        for (int j = 0; j < MAX_HOPS; j++) {
            adjMatrix[i][j] = 0;
        }
    }

    // Initialize the discovered array to all 0s
    memset(discovered, 0, sizeof(discovered));

    // Initialize the distance array to all -1s
    memset(distance, -1, sizeof(distance));

    // Get the hostname of the local machine
    char hostname[1024];
    gethostname(hostname, 1024);

    // Get the IP address of the local machine
    struct hostent *hostent = gethostbyname(hostname);
    char *ip_address = inet_ntoa(*((struct in_addr *)hostent->h_addr_list[0]));

    // Create a UDP socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to the local IP address and port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = inet_addr(ip_address);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for UDP packets
    while (1) {
        char buffer[MAX_BUFFER_SIZE];
        struct sockaddr_in from_addr;
        socklen_t from_addr_len = sizeof(from_addr);
        int recv_bytes = recvfrom(sockfd, buffer, MAX_BUFFER_SIZE, 0, (struct sockaddr *)&from_addr, &from_addr_len);
        if (recv_bytes == -1) {
            perror("recvfrom");
            exit(1);
        }

        // Parse the received packet
        char *ip_address_from = inet_ntoa(from_addr.sin_addr);
        char *message = strstr(buffer, "HELLO");
        if (message != NULL) {
            // If the packet is a HELLO message, send a REPLY message back
            char reply[] = "REPLY";
            if (sendto(sockfd, reply, strlen(reply), 0, (struct sockaddr *)&from_addr, sizeof(from_addr)) == -1) {
                perror("sendto");
                exit(1);
            }

            // Add the host to the adjacency matrix
            int source = atoi(strtok(message, ":"));
            int destination = atoi(strtok(NULL, ":"));
            adjMatrix[source][destination] = 1;
            adjMatrix[destination][source] = 1;

            // Perform a breadth-first search from the source node
            bfs(source);

            // Print the adjacency matrix
            printf("Adjacency matrix:\n");
            printAdjacencyMatrix();

            // Print the discovered array
            printf("Discovered array:\n");
            printDiscoveredArray();

            // Print the distance array
            printf("Distance array:\n");
            printDistanceArray();
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}