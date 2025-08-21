//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <pthread.h>

// Define a thread structure to store thread-specific data
typedef struct thread_data {
    int sockfd;
    struct sockaddr_in *addr;
} thread_data_t;

// Create a new socket and bind it to the specified address
int create_socket(const char *addr, int port) {
    int sockfd;
    struct sockaddr_in saddr;

    // Create a new IPv4 socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Set the socket address
    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(port);
    if (inet_pton(AF_INET, addr, &saddr.sin_addr) != 1) {
        perror("inet_pton");
        close(sockfd);
        return -1;
    }

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&saddr, sizeof(saddr)) < 0) {
        perror("bind");
        close(sockfd);
        return -1;
    }

    return sockfd;
}

// Send a message to the specified address and port
int send_message(int sockfd, const char *addr, int port, const char *msg) {
    struct sockaddr_in saddr;

    // Set the socket address
    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(port);
    if (inet_pton(AF_INET, addr, &saddr.sin_addr) != 1) {
        perror("inet_pton");
        return -1;
    }

    // Send the message
    if (sendto(sockfd, msg, strlen(msg), 0, (struct sockaddr *)&saddr, sizeof(saddr)) < 0) {
        perror("sendto");
        return -1;
    }

    return 0;
}

// Receive a message from the specified address and port
int receive_message(int sockfd, char *buf, int buflen) {
    struct sockaddr_in saddr;
    socklen_t saddrlen = sizeof(saddr);

    // Receive the message
    if (recvfrom(sockfd, buf, buflen, 0, (struct sockaddr *)&saddr, &saddrlen) < 0) {
        perror("recvfrom");
        return -1;
    }

    return 0;
}

// Thread function to handle incoming messages
void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    char buf[1024];

    // Loop forever, receiving and printing messages
    while (1) {
        memset(buf, 0, sizeof(buf));
        if (receive_message(data->sockfd, buf, sizeof(buf)) == 0) {
            printf("Received message: %s\n", buf);
        }
    }

    return NULL;
}

int main(int argc, char **argv) {
    int sockfd;
    pthread_t thread;
    thread_data_t thread_data;

    // Create a new socket
    sockfd = create_socket("0.0.0.0", 5000);
    if (sockfd < 0) {
        return 1;
    }

    // Create a new thread to handle incoming messages
    thread_data.sockfd = sockfd;
    thread_data.addr = NULL;
    if (pthread_create(&thread, NULL, thread_func, &thread_data) != 0) {
        perror("pthread_create");
        close(sockfd);
        return 1;
    }

    // Send a message to the specified address and port
    if (send_message(sockfd, "127.0.0.1", 5000, "Hello from the network topology mapper!") == 0) {
        printf("Sent message: Hello from the network topology mapper!\n");
    }

    // Join the thread
    if (pthread_join(thread, NULL) != 0) {
        perror("pthread_join");
        close(sockfd);
        return 1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}