//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define MAX_SITES 10
#define BUFFER_SIZE 256

// Function prototypes
void display_alert(char *site);
void check_sites(char *current_site);
void signal_handler(int signal);
void simulate_browser_plugin();

// Global variable to indicate the running status of the plugin
volatile sig_atomic_t running = true;

int main() {
    // Set up signal handler to gracefully terminate
    signal(SIGINT, signal_handler);
    
    // Simulating the running of the browser plugin
    simulate_browser_plugin();

    return 0;
}

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("\nTerminating Browser Plugin...\n");
        running = false; // change running status
    }
}

void display_alert(char *site) {
    // Display an alert based on the site visited
    printf("\n** Alert: You have visited: %s **\n", site);
}

void check_sites(char *current_site) {
    // List of predefined sites to check against
    const char *dangerous_sites[MAX_SITES] = {
        "malicious.com",
        "phishing.net",
        "spyware.org",
        "hackerspace.com",
        "unsecured.net",
        "scammy.com",
        "fakebank.com",
        "piratedownloads.com",
        "spyapp.org",
        "illigalware.com"
    };

    // Checking for dangerous sites
    for (int i = 0; i < MAX_SITES; i++) {
        if (strstr(current_site, dangerous_sites[i]) != NULL) {
            display_alert((char*)dangerous_sites[i]);
        }
    }
}

void simulate_browser_plugin() {
    // Simulated browser action with a predefined list of sites
    char *sites_to_visit[] = {
        "example.com",
        "phishing.net",
        "securebank.com",
        "malicious.com",
        "hackerspace.com",
        "randomsite.io",
        "spyware.org",
        "google.com",
        "scammy.com"
    };

    int total_sites = sizeof(sites_to_visit)/sizeof(sites_to_visit[0]);

    // Simulate visiting each site
    for (int i = 0; i < total_sites && running; i++) {
        printf("Visiting site: %s...\n", sites_to_visit[i]);
        check_sites(sites_to_visit[i]);
        sleep(2); // Simulate delay for browsing
    }

    if (running) {
        printf("\nAll sites checked.\n");
    } else {
        printf("Browser plugin stopped prematurely.\n");
    }
}