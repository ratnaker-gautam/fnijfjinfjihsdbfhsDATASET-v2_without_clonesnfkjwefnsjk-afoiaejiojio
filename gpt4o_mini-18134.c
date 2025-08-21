//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define TEMP_FILES_COUNT 5
#define SERVICES_COUNT 4

void clean_temp_files() {
    const char *temp_files[TEMP_FILES_COUNT] = {
        "/tmp/cache_file1.tmp",
        "/tmp/cache_file2.tmp",
        "/tmp/log_file.log",
        "/tmp/old_installation_files/",
        "/tmp/leftover_file.xyz"
    };

    printf("Starting the cleanup of temporary files...\n\n");

    for (int i = 0; i < TEMP_FILES_COUNT; i++) {
        printf("Deleting %s...\n", temp_files[i]);
        // Simulation of file deletion
        sleep(1);
        printf("%s has been cleaned up!\n", temp_files[i]);
    }

    printf("\nTemporary files cleaned successfully!\n");
}

void show_boot_speed_stats(float time_taken) {
    if (time_taken < 5.0) {
        printf("Boot speed seems fantastic at %.2f seconds!\n", time_taken);
    } else if (time_taken < 10.0) {
        printf("Boot speed is okay at %.2f seconds. Consider optimization.\n", time_taken);
    } else {
        printf("Boot speed is slow at %.2f seconds! Time for some major cleanup!\n", time_taken);
    }
}

void recommend_services_to_disable() {
    const char *services[SERVICES_COUNT] = {
        "Bluetooth Service",
        "Printer Spooler",
        "Remote Desktop Service",
        "Voice Recognition"
    };

    printf("\nHere are some services you might want to disable for faster boot:\n");
    for (int i = 0; i < SERVICES_COUNT; i++) {
        printf("- %s\n", services[i]);
    }
}

int main() {
    printf("Welcome to the System Boot Optimizer!\n");
    printf("Let's optimize your boot process and make things more snappy!\n");

    // Simulate boot time
    float boot_time = 8.5;  // seconds
    printf("\nChecking your last boot time...\n");
    sleep(2);
    show_boot_speed_stats(boot_time);
    
    printf("\nNow, let's clean up some files that are slowing you down...\n");
    clean_temp_files();

    recommend_services_to_disable();

    printf("\nAll recommended optimizations have been displayed. Enjoy faster boot times!\n");
    printf("Remember, always keep your system clean and organized!\n");

    return 0;
}