//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_SITES 100
#define MAX_URL_LEN 256
#define MAX_HISTORY 100

// A site to be monitored
typedef struct site {
    char url[MAX_URL_LEN];  // The URL of the site
    int status;             // The current status of the site (0 = down, 1 = up)
    time_t last_checked;    // The last time the site was checked
    time_t history[MAX_HISTORY];  // The history of the site's status
    int history_len;        // The length of the history
} site;

// The global list of sites to be monitored
site sites[MAX_SITES];
int num_sites = 0;

// Function to add a site to the list of sites to be monitored
void add_site(char *url) {
    // Check if the site is already being monitored
    for (int i = 0; i < num_sites; i++) {
        if (strcmp(sites[i].url, url) == 0) {
            return;
        }
    }

    // Add the site to the list
    strcpy(sites[num_sites].url, url);
    sites[num_sites].status = 0;
    sites[num_sites].last_checked = time(NULL);
    sites[num_sites].history_len = 0;
    num_sites++;
}

// Function to check the status of a site
int check_site(site *site) {
    // Check the status of the site using some imaginary method
    int status = rand() % 2;

    // Update the site's status and history
    site->status = status;
    site->history[site->history_len++] = time(NULL);
    if (site->history_len > MAX_HISTORY) {
        site->history_len = MAX_HISTORY;
    }

    return status;
}

// Function to print the status of all sites
void print_status() {
    printf("Site Status:\n");
    for (int i = 0; i < num_sites; i++) {
        printf("%s: %s (last checked: %s)\n", sites[i].url, sites[i].status ? "Up" : "Down", ctime(&sites[i].last_checked));
    }
}

// Function to main loop
int main() {
    // Add some sites to the list of sites to be monitored
    add_site("www.google.com");
    add_site("www.facebook.com");
    add_site("www.amazon.com");

    // Check the status of all sites
    for (int i = 0; i < num_sites; i++) {
        check_site(&sites[i]);
    }

    // Print the status of all sites
    print_status();

    return 0;
}