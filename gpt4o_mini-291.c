//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1024

// Function prototypes
void intro();
void getDiskUsage();
void analyzeDiskSpace();
void reportResults(double used, double total);
void humorUs(char *message);

int main() {
    // Introducing the disk space analyzer program
    intro();

    // Analyzing disk space
    getDiskUsage();

    return 0;
}

// A festive introduction to our program
void intro() {
    humorUs("Welcome to the Disk Space Analyzer!  🎉");
    humorUs("Let's explore your digital jungle to find where all those gigabytes are hiding!");
    humorUs("Press any key to begin your epic quest...");
    getchar(); // Wait for user input
}

// A function to get disk usage information
void getDiskUsage() {
    system("df -h > disk_usage.txt"); // Getting disk usage information
    analyzeDiskSpace(); // Analyzing the output
}

// A function to analyze the disk space from the generated file
void analyzeDiskSpace() {
    FILE *file = fopen("disk_usage.txt", "r");
    if (file == NULL) {
        humorUs("Oops! It seems we hit a snag while trying to read the disk usage file. 🤔");
        return;
    }

    double totalSpace = 0.0, usedSpace = 0.0;
    char line[MAX];

    // Parsing the file and summing up the total and used space
    while (fgets(line, sizeof(line), file) != NULL) {
        if (strstr(line, "/dev/sda")) {
            sscanf(line, "%*s %lfG %lfG", &usedSpace, &totalSpace);
        }
    }

    fclose(file);

    // Reporting the results
    reportResults(usedSpace, totalSpace);
}

// Reporting the results with a sprinkle of humor
void reportResults(double used, double total) {
    double freeSpace = total - used;

    humorUs("Crunching the numbers...");
    humorUs("Finding the hidden treasures of your hard drive... 🗝️");

    if (freeSpace < total * 0.1) {
        humorUs("WARNING: Your disk is more full than a squirrel's cheeks in autumn! 🐿️");
    } else {
        humorUs("Your disk is happily breathing with room to spare! 🌬️");
    }

    printf("Total Disk Space: %.2f GB\n", total);
    printf("Used Disk Space: %.2f GB\n", used);
    printf("Free Disk Space: %.2f GB\n", freeSpace);
}

// A function that puts the humor in 'humor-out'
void humorUs(char *message) {
    printf("%s\n", message);
}