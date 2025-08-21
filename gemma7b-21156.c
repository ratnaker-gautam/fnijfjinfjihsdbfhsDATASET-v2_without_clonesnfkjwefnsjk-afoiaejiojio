//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

// Define the configurable parameters
#define LISTEN_PORT 8080
#define ALLOWED_IP "192.168.1.10"

// Define the list of suspicious activities
#define ACTIVITY_LIST "rm -rf /*, rm -f /*, rm -rf *"

// Function to check if a given activity is suspicious
int is_activity_suspicious(char *activity)
{
    char *pattern = ACTIVITY_LIST;
    return strstr(activity, pattern) != NULL;
}

// Function to handle incoming connections
void handle_connection(int sockfd)
{
    char buffer[MAX_BUFFER_SIZE];
    int read_bytes = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);
    if (read_bytes > 0)
    {
        // Check if the activity is suspicious
        if (is_activity_suspicious(buffer))
        {
            // Log the suspicious activity
            FILE *log_file = fopen("suspicious_activities.log", "a");
            fprintf(log_file, "%s\n", buffer);
            fclose(log_file);

            // Send a warning message to the client
            write(sockfd, "WARNING: Suspicious activity detected.", 38);
        }
    }
    close(sockfd);
}

int main()
{
    // Bind the listen socket to the specified port
    int sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        return -1;
    }

    // Listen for incoming connections
    struct sockaddr_in client_addr;
    int client_len = sizeof(client_addr);
    while (1)
    {
        int new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (new_sockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        // Handle the incoming connection
        handle_connection(new_sockfd);
    }

    return 0;
}