//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Data structures
typedef struct {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *education;
    char *experience;
} Resume;

typedef struct {
    char *key;
    char *value;
    int weight;
} Keyword;

// Helper functions
int compare_keywords(const void *a, const void *b) {
    const Keyword *kw1 = (const Keyword *)a;
    const Keyword *kw2 = (const Keyword *)b;
    return kw1->weight - kw2->weight;
}

// Parsing functions
Resume *parse_resume(FILE *file) {
    Resume *resume = malloc(sizeof(Resume));
    char buffer[1024];
    while (fgets(buffer, 1024, file) != NULL) {
        if (strstr(buffer, "Name:") != NULL) {
            resume->name = strdup(buffer + 6);
        } else if (strstr(buffer, "Email:") != NULL) {
            resume->email = strdup(buffer + 7);
        } else if (strstr(buffer, "Phone:") != NULL) {
            resume->phone = strdup(buffer + 7);
        } else if (strstr(buffer, "Address:") != NULL) {
            resume->address = strdup(buffer + 9);
        } else if (strstr(buffer, "Skills:") != NULL) {
            resume->skills = strdup(buffer + 8);
        } else if (strstr(buffer, "Education:") != NULL) {
            resume->education = strdup(buffer + 11);
        } else if (strstr(buffer, "Experience:") != NULL) {
            resume->experience = strdup(buffer + 12);
        }
    }
    return resume;
}

Keyword *parse_keywords(FILE *file) {
    Keyword *keywords = malloc(sizeof(Keyword) * 100);
    char buffer[1024];
    int i = 0;
    while (fgets(buffer, 1024, file) != NULL) {
        char *key = strtok(buffer, ":");
        char *value = strtok(NULL, "\n");
        int weight = atoi(strtok(NULL, "\n"));
        keywords[i].key = strdup(key);
        keywords[i].value = strdup(value);
        keywords[i].weight = weight;
        i++;
    }
    qsort(keywords, i, sizeof(Keyword), compare_keywords);
    return keywords;
}

// Scoring functions
int score_resume(Resume *resume, Keyword *keywords) {
    int score = 0;
    char *text = resume->skills;
    for (int i = 0; i < strlen(text); i++) {
        text[i] = tolower(text[i]);
    }
    for (int i = 0; i < 100; i++) {
        if (strstr(text, keywords[i].key) != NULL) {
            score += keywords[i].weight;
        }
    }
    return score;
}

// Main function
int main() {
    FILE *resume_file = fopen("resume.txt", "r");
    if (resume_file == NULL) {
        printf("Error opening resume file.\n");
        return 1;
    }
    Resume *resume = parse_resume(resume_file);
    fclose(resume_file);

    FILE *keywords_file = fopen("keywords.txt", "r");
    if (keywords_file == NULL) {
        printf("Error opening keywords file.\n");
        return 1;
    }
    Keyword *keywords = parse_keywords(keywords_file);
    fclose(keywords_file);

    int score = score_resume(resume, keywords);
    printf("Resume score: %d\n", score);

    return 0;
}