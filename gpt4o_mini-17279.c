//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <sys/statvfs.h>
#include <string.h>

void declare_skills() {
    printf("Hear ye, noble knights of the realm! The Disk Space Analyzer hath arrived!\n");
    printf("With these sacred scripts, we shall measure the lands our files occupy!\n\n");
}

void display_gold_and_food(unsigned long long total_space, unsigned long long free_space) {
    unsigned long long used_space = total_space - free_space;
    printf("\nTotal Gold in Treasures: %llu kilobytes\n", total_space);
    printf("Free Spaces in the Kingdom: %llu kilobytes\n", free_space);
    printf("Used Spaces in our Castle: %llu kilobytes\n", used_space);
    
    if (free_space < total_space * 0.1) {
        printf("Beware! The storage space dwindleth away!\n");
    } else {
        printf("Our castle hath ample space to host the banquets!\n");
    }
}

void knight_name(char *path) {
    printf("Verily, let us examine the directory of: %s\n", path);
}

void enter_kingdom() {
    printf("Let us commence the search for treasures...\n");
}

void quest_for_disk_space(const char *path) {
    struct statvfs stat;

    if (statvfs(path, &stat) != 0) {
        perror("Failed to measure the disk space!");
        exit(EXIT_FAILURE);
    }

    unsigned long long total_space = stat.f_blocks * stat.f_frsize / 1024;
    unsigned long long free_space = stat.f_bfree * stat.f_frsize / 1024;

    knight_name((char *)path);
    display_gold_and_food(total_space, free_space);
}

void summon_quit() {
    printf("\nThus concludes our noble quest. Farewell, brave knights!\n");
}

int main(int argc, char *argv[]) {
    declare_skills();
    
    if (argc < 2) {
        printf("No path provided! Please provide the path of the kingdom to be examined.\n");
        return EXIT_FAILURE;
    }
    
    enter_kingdom();
    quest_for_disk_space(argv[1]);
    
    summon_quit();
    
    return EXIT_SUCCESS;
}