//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_USERS 100
#define MAX_NAME_LENGTH 50
#define IP_LENGTH 16
#define CITY_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    char ip[IP_LENGTH];
    char city[CITY_LENGTH];
    time_t login_time;
} User;

void initializeUser(User *user, const char *name, const char *ip, const char *city) {
    strncpy(user->name, name, MAX_NAME_LENGTH);
    strncpy(user->ip, ip, IP_LENGTH);
    strncpy(user->city, city, CITY_LENGTH);
    user->login_time = time(NULL);
}

void printUser(const User *user) {
    printf("User: %s\nIP: %s\nCity: %s\nLogin Time: %s\n\n", 
           user->name, user->ip, user->city, ctime(&(user->login_time)));
}

void benchmarkUserInitialization(int count) {
    User users[MAX_USERS];
    
    const char *names[] = {"Neon", "Synth", "Wraith", "Vortex", "Glitch", "Spike", "Nova", "Cipher"};
    const char *ips[] = {"192.168.1.1", "10.0.0.1", "172.16.0.1", "192.168.0.10", "192.168.0.100", "10.0.1.1", "172.16.1.100", "192.168.0.200"};
    const char *cities[] = {"Netrunner City", "Cyberhaven", "Byteburg", "Neon District", "Glitchtown", "Circuit Valley", "Data Node", "Steel Heights"};

    clock_t start = clock();

    for (int i = 0; i < count; i++) {
        initializeUser(&users[i], names[i % 8], ips[i % 8], cities[i % 8]);
    }

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Initialized %d users in %.4f seconds.\n\n", count, time_spent);
}

void benchmarkUserPrinting(int count) {
    User users[MAX_USERS];
    
    const char *names[] = {"Neon", "Synth", "Wraith", "Vortex", "Glitch", "Spike", "Nova", "Cipher"};
    const char *ips[] = {"192.168.1.1", "10.0.0.1", "172.16.0.1", "192.168.0.10", "192.168.0.100", "10.0.1.1", "172.16.1.100", "192.168.0.200"};
    const char *cities[] = {"Netrunner City", "Cyberhaven", "Byteburg", "Neon District", "Glitchtown", "Circuit Valley", "Data Node", "Steel Heights"};

    for (int i = 0; i < count; i++) {
        initializeUser(&users[i], names[i % 8], ips[i % 8], cities[i % 8]);
    }

    clock_t start = clock();

    for (int i = 0; i < count; i++) {
        printUser(&users[i]);
    }

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Printed %d users in %.4f seconds.\n\n", count, time_spent);
}

int main() {
    int numUsers = 50; // Adjust number of users to benchmark
    printf("=== Cyberpunk User Benchmarking System ===\n");

    benchmarkUserInitialization(numUsers);
    benchmarkUserPrinting(numUsers);

    printf("=== Done! ===\n");
    return 0;
}