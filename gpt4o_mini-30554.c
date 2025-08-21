//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <sys/statvfs.h>
#include <string.h>

void render_banner() {
    printf("===================================\n");
    printf("        Disk Space Analyzer        \n");
    printf("            In Medieval Style      \n");
    printf("===================================\n");
}

void introduce_quest() {
    printf("Welcome, noble squire!\n");
    printf("Thou art on a quest to unveil the secrets of thy disk's fortifications.\n");
    printf("This enchanted program shall reveal the mysteries of the space within.\n");
    printf("Prepare thyself as we embark on this noble undertaking!\n");
}

void display_disk_info(const char* path) {
    struct statvfs disk_info;
  
    if (statvfs(path, &disk_info) != 0) {
        printf("Alas! The realm of storage could not be reached. Verify thy path.\n");
        return;
    }
  
    unsigned long total_space = disk_info.f_blocks * disk_info.f_frsize;
    unsigned long free_space = disk_info.f_bfree * disk_info.f_frsize;
    unsigned long used_space = total_space - free_space;

    printf("\nThy journey reveals the following:\n");
    printf("Total space: %lu bytes\n", total_space);
    printf("Free space: %lu bytes\n", free_space);
    printf("Used space: %lu bytes\n", used_space);
    printf("Thus, be prepared to manage thy resources wisely!\n");
}

void ask_for_path() {
    char path[256];
    printf("Pray, visit the enchanted directory of thy choice (e.g., /home/user): ");
    fgets(path, sizeof(path), stdin);
  
    // Remove newline character
    size_t len = strlen(path);
    if (len > 0 && path[len - 1] == '\n') {
        path[len - 1] = '\0';
    }
  
    display_disk_info(path);
}

void display_footer() {
    printf("===================================\n");
    printf("  Thus concludes thy noble adventure. \n");
    printf("    May thy storage be ever ample! \n");
    printf("         Fare thee well, brave soul.\n");
    printf("===================================\n");
}

int main() {
    render_banner();
    introduce_quest();
    ask_for_path();
    display_footer();

    return 0;
}