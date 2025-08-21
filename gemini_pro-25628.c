//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Alan Turing
/* A Turing-inspired C program to monitor network QoS */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <math.h>
#include <time.h>

/* Define the Turing-inspired constants */
#define ALPHA 1.0
#define BETA  0.9
#define GAMMA 0.8
#define DELTA 0.7

/* Define the network QoS metrics */
#define DELAY          0
#define JITTER         1
#define LOSS_RATE      2
#define BANDWIDTH      3
#define PACKET_SIZE    4

/* Define the network QoS thresholds */
#define DELAY_THRESHOLD          100
#define JITTER_THRESHOLD         50
#define LOSS_RATE_THRESHOLD      10
#define BANDWIDTH_THRESHOLD      1000

/* Define the network QoS states */
#define STATE_GOOD       0
#define STATE_FAIR       1
#define STATE_POOR       2
#define STATE_BAD        3

/* Define the network QoS colors */
#define COLOR_GREEN     "\033[0;32m"
#define COLOR_YELLOW    "\033[0;33m"
#define COLOR_RED       "\033[0;31m"

/* Define the main function */
int main()
{
    //Constants
    float alpha = 0.1;
    float beta = 0.2;
    float gamma = 0.3;
    float delta = 0.4;
    
    // Weights
    float w1 = 0.1;
    float w2 = 0.2;
    float w3 = 0.3;
    float w4 = 0.4;
    
    // Thresholds
    float T1 = 0.1;
    float T2 = 0.2;
    float T3 = 0.3;
    float T4 = 0.4;
    
    // Initialize the network QoS metrics
    float delay = 0.0;
    float jitter = 0.0;
    float loss_rate = 0.0;
    float bandwidth = 0.0;
    float packet_size = 0.0;

    // Initialize the network QoS thresholds
    float delay_threshold = DELAY_THRESHOLD;
    float jitter_threshold = JITTER_THRESHOLD;
    float loss_rate_threshold = LOSS_RATE_THRESHOLD;
    float bandwidth_threshold = BANDWIDTH_THRESHOLD;

    // Initialize the network QoS states
    int delay_state = STATE_GOOD;
    int jitter_state = STATE_GOOD;
    int loss_rate_state = STATE_GOOD;
    int bandwidth_state = STATE_GOOD;

    // Initialize the network QoS colors
    char *delay_color = COLOR_GREEN;
    char *jitter_color = COLOR_GREEN;
    char *loss_rate_color = COLOR_GREEN;
    char *bandwidth_color = COLOR_GREEN;

    // Initialize the time
    time_t start_time = time(NULL);

    // Initialize the network socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Initialize the network address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the network server
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Main loop
    while (1)
    {
        // Get the network QoS metrics
        // delay, jitter, loss_rate, bandwidth, and packet_size are set by another part of code
        
        // Calculate the network QoS states
       
       float QoS_value = w1*delay+w2*jitter+w3*loss_rate+w4*bandwidth; 
       
       if (QoS_value > T1 && QoS_value <= T2)
       {
           delay_state = STATE_FAIR;
           fprintf(stderr, "%sDelay: %f ms\n", delay_color, delay);
       }
       else if (QoS_value > T2 && QoS_value <= T3)
       {
           delay_state = STATE_POOR;
           fprintf(stderr, "%sDelay: %f ms\n", delay_color, delay);
       }
       else if (QoS_value > T3)
       {
           delay_state = STATE_BAD;
           fprintf(stderr, "%sDelay: %f ms\n", delay_color, delay);
       }
       
       if(jitter <= T1)
       {
           jitter_state = STATE_GOOD;
           fprintf(stderr, "%sJitter: %f ms\n", jitter_color, jitter);
       }
       else if(jitter > T1 && jitter <= T2)
       {
           jitter_state = STATE_FAIR;
           fprintf(stderr, "%sJitter: %f ms\n", jitter_color, jitter);
       }
       else if(jitter > T2 && jitter <= T3)
       {
           jitter_state = STATE_POOR;
           fprintf(stderr, "%sJitter: %f ms\n", jitter_color, jitter);
       }
       else
       {
           jitter_state = STATE_BAD;
           fprintf(stderr, "%sJitter: %f ms\n", jitter_color, jitter);
       }
       
       if(loss_rate <= T1)
       {
           loss_rate_state = STATE_GOOD;
           fprintf(stderr, "%sLoss Rate: %f %%\n", loss_rate_color, loss_rate);
       }
       else if(loss_rate > T1 && loss_rate <= T2)
       {
           loss_rate_state = STATE_FAIR;
           fprintf(stderr, "%sLoss Rate: %f %%\n", loss_rate_color, loss_rate);
       }
       else if(loss_rate > T2 && loss_rate <= T3)
       {
           loss_rate_state = STATE_POOR;
           fprintf(stderr, "%sLoss Rate: %f %%\n", loss_rate_color, loss_rate);
       }
       else
       {
           loss_rate_state = STATE_BAD;
           fprintf(stderr, "%sLoss Rate: %f %%\n", loss_rate_color, loss_rate);
       }
       
       if(bandwidth <= T1)
       {
           bandwidth_state = STATE_GOOD;
           fprintf(stderr, "%sBandwidth: %f kbps\n", bandwidth_color, bandwidth);
       }
       else if(bandwidth > T1 && bandwidth <= T2)
       {
           bandwidth_state = STATE_FAIR;
           fprintf(stderr, "%sBandwidth: %f kbps\n", bandwidth_color, bandwidth);
       }
       else if(bandwidth > T2 && bandwidth <= T3)
       {
           bandwidth_state = STATE_POOR;
           fprintf(stderr, "%sBandwidth: %f kbps\n", bandwidth_color, bandwidth);
       }
       else
       {
           bandwidth_state = STATE_BAD;
           fprintf(stderr, "%sBandwidth: %f kbps\n", bandwidth_color, bandwidth);
       }

        // Print the network QoS metrics
        //fprintf(stderr, "Delay: %f ms\n", delay);
        //fprintf(stderr, "Jitter: %f ms\n", jitter);
        //fprintf(stderr, "Loss Rate: %f %%\n", loss_rate);
        //fprintf(stderr, "Bandwidth: %f kbps\n", bandwidth);
        //fprintf(stderr, "Packet Size: %f bytes\n", packet_size);

        // Sleep for 1 second
        sleep(1);
    }

    // Close the network socket
    close(sock);

    return EXIT_SUCCESS;
}