//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The main character, the great detective himself
struct sherlock {
    char    name[20];
    int     age;
    char    address[50];
    char    occupation[20];
};

// The suspects, a list of possible culprits
struct suspect {
    char    name[20];
    int     age;
    char    address[50];
    char    occupation[20];
    int     num_connections;
    char    connections[10][20];
};

// The crime scene, the wireless network we're investigating
struct crime_scene {
    char    ssid[20];
    char    password[20];
    char    encryption[20];
    int     num_devices;
    char    devices[10][20];
};

// Initialize Sherlock Holmes
void init_sherlock(struct sherlock *sherlock) {
    strcpy(sherlock->name, "Sherlock Holmes");
    sherlock->age = 42;
    strcpy(sherlock->address, "221B Baker Street, London");
    strcpy(sherlock->occupation, "Consulting Detective");
}

// Initialize a suspect
void init_suspect(struct suspect *suspect, char *name, int age, char *address, char *occupation) {
    strcpy(suspect->name, name);
    suspect->age = age;
    strcpy(suspect->address, address);
    strcpy(suspect->occupation, occupation);
    suspect->num_connections = 0;
}

// Initialize the crime scene
void init_crime_scene(struct crime_scene *crime_scene, char *ssid, char *password, char *encryption) {
    strcpy(crime_scene->ssid, ssid);
    strcpy(crime_scene->password, password);
    strcpy(crime_scene->encryption, encryption);
    crime_scene->num_devices = 0;
}

// Add a connection to a suspect
void add_connection(struct suspect *suspect, char *connection) {
    strcpy(suspect->connections[suspect->num_connections], connection);
    suspect->num_connections++;
}

// Print the details of a suspect
void print_suspect(struct suspect *suspect) {
    printf("Name: %s\n", suspect->name);
    printf("Age: %d\n", suspect->age);
    printf("Address: %s\n", suspect->address);
    printf("Occupation: %s\n", suspect->occupation);
    printf("Connections:\n");
    for (int i = 0; i < suspect->num_connections; i++) {
        printf(" - %s\n", suspect->connections[i]);
    }
    printf("\n");
}

// Print the details of the crime scene
void print_crime_scene(struct crime_scene *crime_scene) {
    printf("SSID: %s\n", crime_scene->ssid);
    printf("Password: %s\n", crime_scene->password);
    printf("Encryption: %s\n", crime_scene->encryption);
    printf("Devices:\n");
    for (int i = 0; i < crime_scene->num_devices; i++) {
        printf(" - %s\n", crime_scene->devices[i]);
    }
    printf("\n");
}

// The main function, where the investigation begins
int main() {
    // Initialize the main characters
    struct sherlock sherlock;
    init_sherlock(&sherlock);

    // Initialize the suspects
    struct suspect suspects[3];
    init_suspect(&suspects[0], "John Watson", 40, "221B Baker Street, London", "Doctor");
    init_suspect(&suspects[1], "Mycroft Holmes", 45, "10 Downing Street, London", "Government Official");
    init_suspect(&suspects[2], "Irene Adler", 35, "The Strand, London", "Opera Singer");

    // Initialize the crime scene
    struct crime_scene crime_scene;
    init_crime_scene(&crime_scene, "The Red-Headed League", "password123", "WPA2");

    // Add connections to the suspects
    add_connection(&suspects[0], "221B Baker Street, London");
    add_connection(&suspects[0], "The Strand, London");
    add_connection(&suspects[1], "10 Downing Street, London");
    add_connection(&suspects[1], "The British Museum, London");
    add_connection(&suspects[2], "The Strand, London");
    add_connection(&suspects[2], "The Royal Opera House, London");

    // Print the details of the suspects
    printf("Suspects:\n");
    for (int i = 0; i < 3; i++) {
        print_suspect(&suspects[i]);
    }

    // Print the details of the crime scene
    printf("Crime Scene:\n");
    print_crime_scene(&crime_scene);

    // Sherlock's deductions
    printf("My esteemed colleagues, it is elementary, my dear Watson.");
    printf("The culprit is none other than %s.\n", suspects[2].name);
    printf("Her connections to both the crime scene and the other suspects make her the prime suspect.");
    printf("She is the only one who has connections to both the Strand and the Royal Opera House, which are key locations in this case.");
    printf("Furthermore, her occupation as an opera singer gives her the necessary skills to impersonate the voice of the Red-Headed League.");
    printf("Elementary, my dear Watson.");

    return 0;
}