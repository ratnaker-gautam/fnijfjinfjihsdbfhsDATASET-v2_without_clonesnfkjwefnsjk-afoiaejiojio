//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <signal.h>

#define MAX_CONNECTIONS 10
#define MAX_BUFFER_SIZE 1024

char *intrusion_signatures[] = {
    "uname -a; whoami",
    "ls -la | grep .ssh",
    "cat /etc/passwd",
    "netstat -an | grep LISTEN",
    "ps -aux | grep root"
};

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for connections
    if (listen(sockfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept connections
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Spawn a child process to handle the connection
        pid_t child_pid = fork();
        if (child_pid == -1) {
            perror("fork");
            exit(1);
        } else if (child_pid == 0) {
            // Child process
            close(sockfd);

            // Read data from the client
            char buffer[MAX_BUFFER_SIZE];
            int bytes_read = read(client_sockfd, buffer, sizeof(buffer));
            if (bytes_read == -1) {
                perror("read");
                exit(1);
            }

            // Check for intrusion signatures
            for (int i = 0; i < sizeof(intrusion_signatures) / sizeof(char *); i++) {
                if (strstr(buffer, intrusion_signatures[i]) != NULL) {
                    // Intrusion detected!
                    char timestamp[32];
                    time_t t = time(NULL);
                    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&t));
                    printf("[%s] Intrusion detected: %s from %s\n", timestamp, intrusion_signatures[i], inet_ntoa(client_addr.sin_addr));

                    // Send an alert to the administrator
                    char alert[1024];
                    snprintf(alert, sizeof(alert), "Intrusion detected: %s from %s", intrusion_signatures[i], inet_ntoa(client_addr.sin_addr));
                    int alert_sockfd = socket(AF_INET, SOCK_DGRAM, 0);
                    if (alert_sockfd == -1) {
                        perror("socket");
                        exit(1);
                    }
                    struct sockaddr_in alert_addr;
                    alert_addr.sin_family = AF_INET;
                    alert_addr.sin_port = htons(8081);
                    alert_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
                    if (sendto(alert_sockfd, alert, strlen(alert), 0, (struct sockaddr *)&alert_addr, sizeof(alert_addr)) == -1) {
                        perror("sendto");
                        exit(1);
                    }
                    close(alert_sockfd);

                    // Block the client's IP address
                    char block_cmd[1024];
                    snprintf(block_cmd, sizeof(block_cmd), "iptables -A INPUT -s %s -j DROP", inet_ntoa(client_addr.sin_addr));
                    system(block_cmd);

                    // Close the connection
                    close(client_sockfd);
                    exit(0);
                }
            }

            // No intrusion detected
            // Write data to the client
            if (write(client_sockfd, "OK", 2) == -1) {
                perror("write");
                exit(1);
            }

            // Close the connection
            close(client_sockfd);
            exit(0);
        } else {
            // Parent process
            close(client_sockfd);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}