//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VILLAGES 100
#define MAX_NAME_LENGTH 50
#define MAX_DISKS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    long size;
    long used;
    long free;
} Disk;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Disk disks[MAX_DISKS];
    int disk_count;
} Village;

void introduce_village(Village *village) {
    printf("Welcome to the grand village of %s!\n", village->name);
    printf("Herein lie the disks, where thou can store thy treasures!\n");
    printf("We shall analyze the space of each disk, noble peasant.\n");
}

void add_disk(Village *village, const char *disk_name, long total_size) {
    if (village->disk_count < MAX_DISKS) {
        Disk *new_disk = &village->disks[village->disk_count];
        strncpy(new_disk->name, disk_name, MAX_NAME_LENGTH);
        new_disk->size = total_size;
        new_disk->used = 0;
        new_disk->free = total_size;

        village->disk_count++;
    } else {
        printf("Alas! There are too many disks in this village.\n");
    }
}

void use_disk_space(Village *village, const char *disk_name, long amount) {
    for (int i = 0; i < village->disk_count; i++) {
        if (strcmp(village->disks[i].name, disk_name) == 0) {
            if (amount <= village->disks[i].free) {
                village->disks[i].used += amount;
                village->disks[i].free -= amount;
                printf("Ye hath used %ld space from disk %s!\n", amount, disk_name);
            } else {
                printf("Fie! Not enough space on disk %s to use that amount!\n", disk_name);
            }
            return;
        }
    }
    printf("Alas! The disk named %s is not found in this village!\n", disk_name);
}

void display_disk_info(const Village *village) {
    printf("\n----- Disk Space Summary -----\n");
    for (int i = 0; i < village->disk_count; i++) {
        const Disk *disk = &village->disks[i];
        printf("Disk Name: %s\n", disk->name);
        printf("Total Size: %ld\n", disk->size);
        printf("Used Space: %ld\n", disk->used);
        printf("Free Space: %ld\n", disk->free);
        printf("-----------------------------\n");
    }
}

int main() {
    Village village;
    strncpy(village.name, "Valley of Data", MAX_NAME_LENGTH);
    village.disk_count = 0;

    introduce_village(&village);

    add_disk(&village, "Disk of Wisdom", 1000);
    add_disk(&village, "Disk of Valor", 2000);
    
    use_disk_space(&village, "Disk of Wisdom", 250);
    use_disk_space(&village, "Disk of Valor", 600);
    use_disk_space(&village, "Disk of Valour", 300); // Invalid disk
    use_disk_space(&village, "Disk of Wisdom", 800); // Not enough space

    display_disk_info(&village);

    printf("May your data prosper and your disks remain full, noble citizen!\n");

    return 0;
}