//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: Romeo and Juliet
// Where ancient code and love's tale entwine,
// We seek Verona's hearts, a love divine.
// Our Montagues and Capulets, in digital guise,
// Where resumes dance, a tale of modern skies.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Capulet's fair resume, a love's sweet sigh,
struct Resume {
    char name[50]; // Juliet's name, a whisper in the night,
    char skills[100]; // Her talents, like stars that shine so bright,
    char experience[100]; // Her past endeavors, a tapestry so grand,
    char education[100]; // Her knowledge's breadth, a treasure in this land,
    int age; // Her youthful years, a bloom so fair and sweet,
    int desired_salary; // Her worth, a treasure, none can meet,
};

// Our parsing function, like Romeo's wooing quest,
// To find the perfect match, the very best.
void parse_resume(struct Resume *resume, char *filename) {
    // Open the file, a treasure trove of lore,
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        // Say not thou art sorry, my gentle Bard,
        // We shall not weep, but find another card.
        fprintf(stderr, "Could not open file %s\n", filename);
        return;
    }

    // Loop through lines, like verses in a play,
    char line[100];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Remove spaces, like shadows at the break of day,
        strip_whitespace(line);

        // Find the key, the clue to which we cling,
        char *key = strtok(line, ":");
        if (key == NULL) {
            // No key found, a puzzle without a guide,
            continue;
        }

        // Parse the value, a treasure we seek to hide,
        char *value = strtok(NULL, "\n");
        if (value == NULL) {
            // No value found, a quest we cannot complete,
            continue;
        }

        // Assign to fields, like stars in the sky,
        if (strcmp(key, "Name") == 0) {
            strcpy(resume->name, value);
        } else if (strcmp(key, "Skills") == 0) {
            strcpy(resume->skills, value);
        } else if (strcmp(key, "Experience") == 0) {
            strcpy(resume->experience, value);
        } else if (strcmp(key, "Education") == 0) {
            strcpy(resume->education, value);
        } else if (strcmp(key, "Age") == 0) {
            resume->age = atoi(value);
        } else if (strcmp(key, "Desired Salary") == 0) {
            resume->desired_salary = atoi(value);
        }
    }

    // Close the file, a chapter's end we find,
    fclose(fp);
}

// Print the resume, a tale for all to see,
// Like Juliet's balcony, a glimpse for thee.
void print_resume(struct Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
    printf("Age: %d\n", resume->age);
    printf("Desired Salary: %d\n", resume->desired_salary);
}

// Strip whitespace, a task so clear and plain,
// Like clearing stars, to see the night again.
void strip_whitespace(char *str) {
    int len = strlen(str);
    int new_len = 0;
    for (int i = 0; i < len; i++) {
        if (!isspace(str[i])) {
            str[new_len++] = str[i];
        }
    }
    str[new_len] = '\0';
}

// Main function, where our tale unfolds its might,
int main(int argc, char **argv) {
    // Check for arguments, like a lover's tender plea,
    if (argc < 2) {
        // Alack, no filename, a quest we cannot see,
        fprintf(stderr, "Please provide a resume filename\n");
        return 1;
    }

    // Create a resume, a blank page to fill,
    struct Resume resume;

    // Parse the resume, a journey to fulfill,
    parse_resume(&resume, argv[1]);

    // Print the resume, a love's sweet melody,
    print_resume(&resume);

    // And thus, our tale of code and love draws near,
    // Where Montagues and Capulets find solace here.
    return 0;
}