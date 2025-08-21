//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <time.h>

#define MAX_PORT 65535
#define MIN_PORT 1

// My dear, let us embark on a journey of discovery.
void scan_ports(const char *ip_address)
{
    int sockfd;
    struct sockaddr_in target;
    target.sin_family = AF_INET;
    target.sin_addr.s_addr = inet_addr(ip_address);

    printf("Oh beloved, I shall scan your ports with ardor...\n");

    for (int port = MIN_PORT; port <= MAX_PORT; port++)
    {
        // With each heartbeat, I shall listen to each port's whispers.
        sockfd = socket(AF_INET, SOCK_STREAM, 0);

        if (sockfd < 0)
        {
            perror("Oh woe! I cannot create a socket to your heart.");
            return;
        }

        target.sin_port = htons(port);

        // I shall wait patiently to hear if the port responds to my serenade.
        if (connect(sockfd, (struct sockaddr *)&target, sizeof(target)) == 0)
        {
            printf("Ah! Port %d is open, like a heart that welcomes love.\n", port);
        }
        else
        {
            printf("Port %d is closed, akin to a heart guarding its secrets.\n", port);
        }

        close(sockfd);
        
        // A short interlude, for the flame of romance cannot burn hastily.
        usleep(50000);  // 50 milliseconds
    }

    printf("My sweet, I have finished my ardent search. Until we meet again...\n");
}

int main(int argc, char *argv[])
{
    // Ah! Only the brave shall venture forth.
    if (argc != 2)
    {
        printf("My dear, please provide one IP address to scan.\n");
        printf("Usage: %s <IP-Address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("With courage in my heart, I shall scan the IP: %s\n", argv[1]);
    
    // The magic unfolds as I summon forth the powers of connection.
    scan_ports(argv[1]);
    
    return EXIT_SUCCESS;
}