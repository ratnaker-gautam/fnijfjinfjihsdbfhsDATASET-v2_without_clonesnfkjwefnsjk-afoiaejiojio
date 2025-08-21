//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_VIDEOS 1000
#define MAX_LIKES 1000000
#define ALONGTIME_MIN 200; // years
#define ALONGTIME_MAX 5000 // years

typedef struct {
    char name[50];
    long int distance; // in light-years
    double suitability; // range between 0 and 1
    int alien_life_detected;
} Planet;

typedef struct {
    char title[100];
    int views;
    int likes;
} Video;

int random_in_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

double calculate_probability(double score) {
    if (score < 0.05) {
        return 0.01; // Very low probability
    } else if (score < 0.2) {
        return 0.1; // Low probability
    } else if (score < 0.5) {
        return 0.4; // Moderate probability
    } else {
        return 0.75; // High probability
    }
}

void analyze_planets(Planet planets[], int count) {
    printf("\nAnalyzing Alien Invasion Probability...\n");
    for (int i = 0; i < count; i++) {
        double score = (planets[i].suitability * planets[i].alien_life_detected) / planets[i].distance;
        double probability = calculate_probability(score);
        printf("Planet: %s - Distance: %ld light-years, Suitability: %.2f, Alien Life Detect: %d, Probability: %.2f%%\n", 
                planets[i].name, planets[i].distance, planets[i].suitability, planets[i].alien_life_detected, probability * 100);
    }
}

void generate_planets(Planet planets[], int count) {
    const char *names[] = {"Zartron", "Quorlith", "Elyndor", "Mirkal", "Othara", "Xenox", "Fyarne", "Glarthok"};
    for (int i = 0; i < count; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s_%d", names[random_in_range(0, 7)], i + 1);
        planets[i].distance = random_in_range(1, 10000); // up to 10000 light-years
        planets[i].suitability = (double) random_in_range(1, 100) / 100.0; // range between 0 and 1
        planets[i].alien_life_detected = random_in_range(0, 1); // 0 or 1
    }
}

void generate_videos(Video videos[], int count) {
    const char *titles[] = {"UFO caught on camera", "Alien Encounter", "Are We Alone?", "Life on Mars", "The Science of UFOs"};
    for (int i = 0; i < count; i++) {
        snprintf(videos[i].title, sizeof(videos[i].title), "%s_%d", titles[random_in_range(0, 4)], i + 1);
        videos[i].views = random_in_range(1000, 1000000); // Random views between 1000 and 1 million
        videos[i].likes = random_in_range(0, videos[i].views); // Likes can't be more than views
    }
}

void display_videos(Video videos[], int count) {
    printf("\nTrending Alien Videos:\n");
    for (int i = 0; i < count; i++) {
        printf("Video Title: %s - Views: %d - Likes: %d\n", videos[i].title, videos[i].views, videos[i].likes);
    }
}

int main() {
    srand(time(0));

    Planet planets[MAX_PLANETS];
    Video videos[MAX_VIDEOS];

    int planet_count = random_in_range(5, 15); // Random number of planets
    generate_planets(planets, planet_count);
    analyze_planets(planets, planet_count);
    
    int video_count = random_in_range(5, 15); // Random number of videos
    generate_videos(videos, video_count);
    display_videos(videos, video_count);

    return 0;
}