//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>

#define CRON_ENTRY_SIZE 1024
#define CRON_FILE "/etc/crontab"

int main(void) {
    // Create a new cron entry
    struct crontab_entry {
        char name[16];
        char command[1024];
    };
    struct crontab_entry new_entry;

    // Fill in the new entry with the custom script and name
    strcpy(new_entry.name, "My Custom Script");
    strcpy(new_entry.command, "/path/to/custom/script.sh");

    // Open the crontab file and write the new entry
    FILE *f = fopen(CRON_FILE, "r+");
    if (f == NULL) {
        perror("Failed to open crontab file");
        return 1;
    }
    size_t len = strlen(new_entry.command);
    if (fwrite(&new_entry, sizeof(struct crontab_entry), 1, f) != 1) {
        perror("Failed to write new entry to crontab file");
        fclose(f);
        return 1;
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        perror("Failed to seek to end of file");
        fclose(f);
        return 1;
    }
    if (len > 0 && fwrite(new_entry.command, 1, len, f) != len) {
        perror("Failed to write command to crontab file");
        fclose(f);
        return 1;
    }
    if (fclose(f) != 0) {
        perror("Failed to close crontab file");
        return 1;
    }

    // Reload the crontab file to pick up the new entry
    if (syscall(SYS_reboot) == -1) {
        perror("Failed to reboot");
        return 1;
    }

    return 0;
}