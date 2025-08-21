//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPS 10
#define APP_NAME_LEN 50
#define LOG_FILE "boot_optimizer_log.txt"

typedef struct {
    char name[APP_NAME_LEN];
    int enabled;
} StartupApp;

void initialize_apps(StartupApp apps[], const char *default_apps[], int count) {
    for (int i = 0; i < count; i++) {
        strncpy(apps[i].name, default_apps[i], APP_NAME_LEN);
        apps[i].enabled = 1; // All apps are enabled by default
    }
}

void display_apps(const StartupApp apps[], int count) {
    printf("\nStartup Applications:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s [%s]\n", 
               i + 1, 
               apps[i].name, 
               apps[i].enabled ? "Enabled" : "Disabled");
    }
}

void toggle_app(StartupApp *app) {
    app->enabled = !app->enabled;
}

void log_selection(const StartupApp apps[], int count) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Unable to open log file");
        return;
    }
    fprintf(log_file, "User selections:\n");
    for (int i = 0; i < count; i++) {
        fprintf(log_file, "%s: %s\n", 
                apps[i].name, 
                apps[i].enabled ? "Enabled" : "Disabled");
    }
    fclose(log_file);
}

void display_menu() {
    printf("\n=== Boot Optimizer ===\n");
    printf("1. Display Startup Applications\n");
    printf("2. Toggle Application\n");
    printf("3. Save and Exit\n");
    printf("4. Exit without saving\n");
}

int main() {
    StartupApp apps[MAX_APPS];
    const char *default_apps[MAX_APPS] = {
        "Network Manager", 
        "Bluetooth Service", 
        "System Update Service", 
        "Cloud Backup", 
        "User Login Helper", 
        "Firewall", 
        "Custom Application A", 
        "Custom Application B", 
        "Screen Brightness Service", 
        "Hotkey Daemon"
    };
    
    int app_count = 10;
    initialize_apps(apps, default_apps, app_count);
    
    int choice;
    do {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                display_apps(apps, app_count);
                break;
            case 2: {
                int app_index;
                printf("Enter the application number to toggle (1-%d): ", app_count);
                scanf("%d", &app_index);
                if (app_index >= 1 && app_index <= app_count) {
                    toggle_app(&apps[app_index - 1]);
                    printf("Toggled %s successfully.\n", apps[app_index - 1].name);
                } else {
                    printf("Invalid application number.\n");
                }
                break;
            }
            case 3:
                log_selection(apps, app_count);
                printf("User selections saved. Exiting...\n");
                break;
            case 4:
                printf("Exiting without saving changes...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3 && choice != 4);
    
    return 0;
}