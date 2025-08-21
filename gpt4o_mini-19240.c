//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define SIZE 256
#define DOOR_KEY "open sesame"
#define RAIN_DROPS 10
#define CLOUDS 5

void open_door(const char *key) {
    if (strcmp(key, DOOR_KEY) == 0) {
        printf("The door creaks open, revealing a realm of binary butterflies fluttering...\n");
    } else {
        printf("The door mocks your attempts, whispering riddles of lost packets...\n");
    }
}

void rain_drops() {
    printf("You gaze up as spectral servers rain drops of shimmering data onto the ground...\n");
    for (int i = 0; i < RAIN_DROPS; i++) {
        usleep(500000);
        printf("A raindrop of %d bits \n", rand() % 1024);
    }
}

void create_clouds(int num) {
    printf("Clouds begin to gather, each a fluffy repository of forgotten dreams...\n");
    for (int i = 0; i < num; i++) {
        usleep(500000);
        printf("A cloud of %d MB emerges, holding secrets of long-lost configurations...\n", (rand() % 50) + 1);
    }
}

void dance_with_files(const char *file_name) {
    printf("You join a waltz with the file '%s', its permissions shine under the digital disco lights...\n", file_name);
    struct stat file_stat;
    if (stat(file_name, &file_stat) == 0) {
        printf("Size: %lld bytes, Owner: UID %d, Last accessed: %s\n", (long long)file_stat.st_size, file_stat.st_uid, ctime(&file_stat.st_atime));
    } else {
        perror("The file eludes your grasp, a phantom in the system...");
    }
}

void echo_bubbles() {
    printf("The console starts echoing back whispers from the void:\n");
    for (int i = 0; i < 5; i++) {
        usleep(700000);
        printf("Bubble %d:  %s\n", i + 1, "echo... echo... darkness welcomes your commands...");
    }
}

int main() {
    srand(time(NULL));
    
    char key_input[SIZE];
    printf("Speak the secret to open the door: ");
    fgets(key_input, SIZE, stdin);
    key_input[strcspn(key_input, "\n")] = 0; // Remove newline character
    open_door(key_input);

    rain_drops();
    
    create_clouds(CLOUDS);
    
    char file_name[SIZE] = "mystical_file.txt";
    dance_with_files(file_name);
    
    echo_bubbles();

    printf("As the digital night descends, you close your eyes, surrendering to the chaos...\n");
    
    return 0;
}