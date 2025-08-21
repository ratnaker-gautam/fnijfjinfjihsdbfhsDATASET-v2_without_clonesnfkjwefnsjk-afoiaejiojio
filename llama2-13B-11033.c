//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store information about a phone number
struct phone_number {
    char *number;
    char *owner;
    int calls_made;
    int calls_received;
    double avg_call_duration;
    double std_dev_call_duration;
};

// Function to initialize a phone number structure
void init_phone_number(struct phone_number *phone) {
    phone->number = NULL;
    phone->owner = NULL;
    phone->calls_made = 0;
    phone->calls_received = 0;
    phone->avg_call_duration = 0.0;
    phone->std_dev_call_duration = 0.0;
}

// Function to add a call to a phone number
void add_call(struct phone_number *phone, int duration) {
    phone->calls_made++;
    phone->avg_call_duration += duration;
    phone->std_dev_call_duration += (duration - phone->avg_call_duration) * (duration - phone->avg_call_duration);
}

// Function to display statistical information about a phone number
void display_stats(struct phone_number *phone) {
    printf("Phone number: %s\n", phone->number);
    printf("Owner: %s\n", phone->owner);
    printf("Calls made: %d\n", phone->calls_made);
    printf("Calls received: %d\n", phone->calls_received);
    printf("Average call duration: %g minutes\n", phone->avg_call_duration / 60.0);
    printf("Standard deviation of call duration: %g minutes\n", sqrt(phone->std_dev_call_duration / (phone->calls_made - 1)));
}

int main() {
    struct phone_number phone;
    init_phone_number(&phone);

    // Add some calls to the phone number
    add_call(&phone, 30);
    add_call(&phone, 20);
    add_call(&phone, 45);
    add_call(&phone, 15);

    // Display statistical information about the phone number
    display_stats(&phone);

    return 0;
}