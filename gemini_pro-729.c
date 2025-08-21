//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Sherlock's deductions
typedef struct {
    char *ip_address;
    char *timestamp;
    int num_failed_logins;
    int num_successful_logins;
} deduction;

// Watson's observations
typedef struct {
    char *ip_address;
    char *timestamp;
    char *username;
    char *password;
    int success;
} observation;

// Function to compare two deductions
int compare_deductions(const void *a, const void *b) {
    deduction *d1 = (deduction *)a;
    deduction *d2 = (deduction *)b;

    if (strcmp(d1->ip_address, d2->ip_address) == 0) {
        if (strcmp(d1->timestamp, d2->timestamp) == 0) {
            return d2->num_failed_logins - d1->num_failed_logins;
        } else {
            return strcmp(d1->timestamp, d2->timestamp);
        }
    } else {
        return strcmp(d1->ip_address, d2->ip_address);
    }
}

// Function to print a deduction
void print_deduction(deduction *d) {
    printf("IP Address: %s\n", d->ip_address);
    printf("Timestamp: %s\n", d->timestamp);
    printf("Number of Failed Logins: %d\n", d->num_failed_logins);
    printf("Number of Successful Logins: %d\n\n", d->num_successful_logins);
}

// Main function
int main() {
    // Initialize Sherlock's deductions and Watson's observations
    deduction deductions[100];
    observation observations[100];

    // Seed the random number generator
    srand(time(NULL));

    // Generate 100 random observations
    for (int i = 0; i < 100; i++) {
        observations[i].ip_address = malloc(16);
        observations[i].timestamp = malloc(20);
        observations[i].username = malloc(10);
        observations[i].password = malloc(10);
        observations[i].success = rand() % 2;

        sprintf(observations[i].ip_address, "%d.%d.%d.%d", rand() % 256, rand() % 256, rand() % 256, rand() % 256);
        sprintf(observations[i].timestamp, "%d-%d-%d %d:%d:%d", rand() % 100, rand() % 12, rand() % 31, rand() % 24, rand() % 60, rand() % 60);
        sprintf(observations[i].username, "user%d", rand() % 100);
        sprintf(observations[i].password, "password%d", rand() % 100);
    }

    // Deduce the intrusion attempts
    int num_deductions = 0;
    for (int i = 0; i < 100; i++) {
        int found = 0;
        for (int j = 0; j < num_deductions; j++) {
            if (strcmp(observations[i].ip_address, deductions[j].ip_address) == 0) {
                if (strcmp(observations[i].timestamp, deductions[j].timestamp) == 0) {
                    if (observations[i].success == 0) {
                        deductions[j].num_failed_logins++;
                    } else {
                        deductions[j].num_successful_logins++;
                    }
                    found = 1;
                    break;
                }
            }
        }

        if (!found) {
            deductions[num_deductions].ip_address = malloc(16);
            deductions[num_deductions].timestamp = malloc(20);
            deductions[num_deductions].num_failed_logins = 0;
            deductions[num_deductions].num_successful_logins = 0;

            strcpy(deductions[num_deductions].ip_address, observations[i].ip_address);
            strcpy(deductions[num_deductions].timestamp, observations[i].timestamp);
            if (observations[i].success == 0) {
                deductions[num_deductions].num_failed_logins++;
            } else {
                deductions[num_deductions].num_successful_logins++;
            }

            num_deductions++;
        }
    }

    // Sort the deductions by IP address and timestamp
    qsort(deductions, num_deductions, sizeof(deduction), compare_deductions);

    // Print the deductions
    for (int i = 0; i < num_deductions; i++) {
        print_deduction(&deductions[i]);
    }

    return 0;
}