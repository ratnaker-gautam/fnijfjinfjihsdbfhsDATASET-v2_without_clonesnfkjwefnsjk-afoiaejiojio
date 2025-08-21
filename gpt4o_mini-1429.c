//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/statvfs.h>

void love_note() {
    printf("    ♥♥♥ Disk Space Analyzer - A Romantic Journey ♥♥♥    \n\n");
    printf("In the realm of digital spaces we roam,\n");
    printf("Each byte a drop, each file a home.\n");
    printf("I whisper sweet nothings to your storage,\n");
    printf("Let’s explore your vast disk courage.\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
}

void analyze_disk(const char *path) {
    struct statvfs stat;

    if (statvfs(path, &stat) != 0) {
        perror("Could not retrieve disk space details");
        return;
    }

    unsigned long total = stat.f_blocks * stat.f_frsize;
    unsigned long used = (stat.f_blocks - stat.f_bfree) * stat.f_frsize;
    unsigned long free = stat.f_bfree * stat.f_frsize;

    printf("Your love disk at '%s' holds:\n", path);
    printf("    Total Space: %.2f GB\n", total / (1024.0 * 1024.0 * 1024.0));
    printf("    Used Space:  %.2f GB\n", used  / (1024.0 * 1024.0 * 1024.0));
    printf("    Free Space:  %.2f GB\n", free  / (1024.0 * 1024.0 * 1024.0));
    printf("A perfect sequence of love awaits in these bytes.\n");
}

void cherish_space(const char *path) {
    printf("\nOh my beloved, let us venture together into the heart of '%s'.\n", path);
    analyze_disk(path);
    printf("We danced through the corridors of directories,\n");
    printf("Every file a memory, a treasured story.\n");
}

int main(int argc, char *argv[]) {
    love_note();
    
    if (argc < 2) {
        printf("Do you have a special path for me to explore? \n");
        printf("Usage: %s <path>\n", argv[0]);
        return 1;
    }

    cherish_space(argv[1]);
    
    printf("\nThank you for sharing your disk with me.\n");
    printf("Each GB holds whispers of a digital serenade.\n");
    printf("May our romance last as long as the space we’ve shared! ♥\n");
    
    return 0;
}