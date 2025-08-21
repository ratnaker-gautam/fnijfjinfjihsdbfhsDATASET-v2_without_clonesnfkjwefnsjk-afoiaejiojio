//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to parse a resume and extract relevant information
void parseResume(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file '%s'\n", filename);
        return;
    }
    
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            printf("%s\n", word);
            word = strtok(NULL, " ");
        }
    }
    
    fclose(file);
}

int main() {
    srand(time(NULL));
    
    // Generate random resume data
    char* skill1 = "Python";
    char* skill2 = "Java";
    char* skill3 = "C++";
    int age = 25;
    
    // Parse the resume and extract relevant information
    parseResume("resume.txt");
    
    // Calculate mean, median, and standard deviation of skills
    float mean[3] = {0.0, 0.0, 0.0};
    int count[3] = {0, 0, 0};
    for (int i = 0; i < 100; i++) {
        int skillIndex = rand() % 3;
        if (skillIndex == 0) {
            mean[0] += skill1[rand() % strlen(skill1)];
            count[0]++;
        } else if (skillIndex == 1) {
            mean[1] += skill2[rand() % strlen(skill2)];
            count[1]++;
        } else {
            mean[2] += skill3[rand() % strlen(skill3)];
            count[2]++;
        }
    }
    mean[0] /= count[0];
    mean[1] /= count[1];
    mean[2] /= count[2];
    float sum = 0.0;
    for (int i = 0; i < 3; i++) {
        sum += powf(mean[i] - 0.5, 2);
    }
    sum /= 3.0;
    float stdev = sqrtf(sum);
    
    // Print out the results
    printf("Mean: %f\n", mean[0]);
    printf("Median: %f\n", mean[1]);
    printf("Standard Deviation: %f\n", stdev);
    
    return 0;
}