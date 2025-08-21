//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <time.h>

#define MAX_SERVERS 5
#define MEASUREMENTS 5
#define BUFFER_SIZE 1024

typedef struct {
    char name[50];
    char ip_address[16];
    double latency[MEASUREMENTS];
    double packet_loss;
} Server;

void get_latency(Server *server);
void get_packet_loss(Server *server);
void display_results(Server *server);
void perform_shape_shift(Server *server, int mode);

int main() {
    Server servers[MAX_SERVERS] = {
        {"Google DNS", "8.8.8.8"},
        {"Cloudflare DNS", "1.1.1.1"},
        {"OpenDNS", "208.67.222.222"},
        {"Quad9", "9.9.9.9"},
        {"Comodo", "8.26.56.26"}
    };

    // Monitor QoS in a shape-shifting style
    int mode = 0;
    while (1) {
        for (int i = 0; i < MAX_SERVERS; i++) {
            get_latency(&servers[i]);
            get_packet_loss(&servers[i]);
            display_results(&servers[i]);
            perform_shape_shift(&servers[i], mode);
            printf("\n");
            sleep(2);
        }
        mode = (mode + 1) % 3; // Change shape-shifting mode
    }
    return 0;
}

void get_latency(Server *server) {
    struct timeval start, end;
    const char *ping = "ping -c 1 -W 1 ";
    char command[BUFFER_SIZE];
    FILE *fp;

    for (int i = 0; i < MEASUREMENTS; i++) {
        sprintf(command, "%s%s", ping, server->ip_address);
        gettimeofday(&start, NULL);
        fp = popen(command, "r");
        if (fp != NULL) {
            while (fgets(command, sizeof(command), fp) != NULL) {
                if (strstr(command, "time=")) {
                    sscanf(command, "%*[^=]=%lf", &server->latency[i]);
                    break;
                }
            }
            pclose(fp);
        } else {
            server->latency[i] = -1.0; // Measurement failed
        }
        sleep(1); // Wait before sending next ping
    }
}

void get_packet_loss(Server *server) {
    const char *ping = "ping -c 5 ";
    char command[BUFFER_SIZE];
    FILE *fp;
    int received = 0, transmitted = 0;

    sprintf(command, "%s%s", ping, server->ip_address);
    fp = popen(command, "r");
    if (fp != NULL) {
        while (fgets(command, sizeof(command), fp) != NULL) {
            if (strstr(command, "packet loss")) {
                sscanf(command, "%*d received, %d", &received);
                sscanf(command, "%*d transmitted", &transmitted);
                break;
            }
        }
        pclose(fp);
    } else {
        server->packet_loss = -1.0; // Measurement failed
        return;
    }
    server->packet_loss = (((double)(transmitted - received) / transmitted) * 100.0);
}

void display_results(Server *server) {
    printf("Results for %s (%s):\n", server->name, server->ip_address);
    printf("Latency Measurements (ms): ");
    for (int i = 0; i < MEASUREMENTS; i++) {
        printf("%s%.2f ", (server->latency[i] >= 0.0 ? "" : "N/A "), 
                         (server->latency[i] >= 0.0 ? server->latency[i] : 0.0));
    }
    printf("\nPacket Loss: %.2f%%\n", server->packet_loss);
}

void perform_shape_shift(Server *server, int mode) {
    // Shape-shifting display based on mode
    switch (mode) {
        case 0:
            printf("Shapeshifting effect: Oscillating colors!\n");
            break;
        case 1:
            printf("Shapeshifting effect: Rolling text!\n");
            break;
        case 2:
            printf("Shapeshifting effect: Pulsating text!\n");
            break;
        default:
            break;
    }
}