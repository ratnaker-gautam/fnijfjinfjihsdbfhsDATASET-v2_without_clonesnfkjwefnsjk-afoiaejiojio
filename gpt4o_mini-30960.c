//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_LENGTH 256

typedef struct {
    char event_type[MAX_LENGTH];
    char source_ip[MAX_LENGTH];
    char target_ip[MAX_LENGTH];
    time_t timestamp;
} Event;

Event event_log[MAX_EVENTS];
int event_count = 0;

void log_event(const char *event_type, const char *source_ip, const char *target_ip) {
    if (event_count < MAX_EVENTS) {
        strcpy(event_log[event_count].event_type, event_type);
        strcpy(event_log[event_count].source_ip, source_ip);
        strcpy(event_log[event_count].target_ip, target_ip);
        event_log[event_count].timestamp = time(NULL);
        event_count++;
    } else {
        printf("Event log full, haunting the data.\n");
    }
}

void surreal_inspection() {
    printf("Dreams of intrusion dance in the midnight air...\n");
    for (int i = 0; i < event_count; i++) {
        if (strstr(event_log[i].event_type, "suspicious") != NULL) {
            printf("A shadow moved in the network:\n");
            printf("Type: %s\nSource: %s\nTarget: %s\nTime: %s",
                   event_log[i].event_type,
                   event_log[i].source_ip,
                   event_log[i].target_ip,
                   ctime(&event_log[i].timestamp));
        } 
    }
}

void handle_intrusion(const char *source_ip, const char *target_ip) {
    printf("With the flick of a wrist, a digital phoenix rises:\n");
    log_event("suspicious activity", source_ip, target_ip);
}

void butterfly_effect() {
    // A paradoxical function that merely logs something peaceful
    printf("A butterfly flaps its wings...\n");
    log_event("peaceful moment", "0.0.0.0", "255.255.255.255");
}

int main() {
    char choice[MAX_LENGTH];
    
    printf("Welcome to the Surreal Intrusion Detection System!\n");
    printf("What shall we capture today? (log/investigate/exit)\n");

    while (1) {
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove newline character

        if (strcmp(choice, "log") == 0) {
            char source[MAX_LENGTH], target[MAX_LENGTH];
            printf("Enter source IP: ");
            fgets(source, sizeof(source), stdin);
            source[strcspn(source, "\n")] = 0;
            printf("Enter target IP: ");
            fgets(target, sizeof(target), stdin);
            target[strcspn(target, "\n")] = 0;

            handle_intrusion(source, target);
        } else if (strcmp(choice, "investigate") == 0) {
            surreal_inspection();
        } else if (strcmp(choice, "exit") == 0) {
            printf("The digital dream ebbs away...\n");
            break;
        } else {
            printf("The words escape like wisps of smoke...\n");
        }
        
        butterfly_effect(); // Every interaction leads to peace somewhere
    }

    return 0;
}