//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_ALERTS 50
#define IP_LOG_FILE "ip_logs.txt"

typedef struct {
    char ip_address[16];
    int count;
} Alert;

Alert alerts[MAX_ALERTS];
int alert_count = 0;

void add_alert(const char *ip) {
    for (int i = 0; i < alert_count; i++) {
        if (strcmp(alerts[i].ip_address, ip) == 0) {
            alerts[i].count++;
            return;
        }
    }
    strcpy(alerts[alert_count].ip_address, ip);
    alerts[alert_count].count = 1;
    alert_count++;
}

void log_ip(const char *ip) {
    FILE *file = fopen(IP_LOG_FILE, "a");
    if (file) {
        fprintf(file, "%s\n", ip);
        fclose(file);
        printf("Logged: %s\n", ip);
    } else {
        perror("Error opening log file");
    }
}

void display_alerts() {
    printf("\n*** Intrusion Alerts ***\n");
    for (int i = 0; i < alert_count; i++) {
        printf("IP: %s | Count: %d\n", alerts[i].ip_address, alerts[i].count);
    }
    printf("************************\n");
}

bool is_attack_vector(const char *ip) {
    // Here you can define how you recognize an attack vector. 
    // For demonstration, let's assume any IP with more than 5 logs in a minute is suspicious
    return (rand() % 10) > 5; // Random logic for demonstration; you can replace this with real checks
}

void process_log(const char *line) {
    char ip[16];
    sscanf(line, "%15s", ip);
    log_ip(ip);
    
    if (is_attack_vector(ip)) {
        printf("!!! Attack detected from IP: %s !!!\n", ip);
        add_alert(ip);
    }
}

void read_logs() {
    FILE *file = fopen(IP_LOG_FILE, "r");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }

    char line[MAX_LOG_SIZE];
    while (fgets(line, sizeof(line), file)) {
        process_log(line);
    }
    fclose(file);
    display_alerts();
}

int main() {
    srand(time(NULL)); // Initialize random seed
    printf("Welcome to the Exciting C Intrusion Detection System!\n");
    
    // Simulate incoming logs (You can replace this with actual log data input)
    printf("Simulating incoming IP logs...\n");
    const char *example_ips[] = {
        "192.168.1.1",
        "192.168.1.2",
        "192.168.1.3",
        "192.168.1.1",
        "192.168.1.4",
        "192.168.1.1",
        "192.168.1.5",
        "192.168.1.2",
        "192.168.1.1",
        "192.168.1.6",
    };
    
    for (int i = 0; i < 10; i++) {
        log_ip(example_ips[i]);
        
        if (is_attack_vector(example_ips[i])) {
            printf("!!! Attack detected from IP: %s !!!\n", example_ips[i]);
            add_alert(example_ips[i]);
        }
    }

    read_logs();

    // Clean up - Show alerts at the end
    display_alerts();
    return 0;
}