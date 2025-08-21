//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: relaxed
// Welcome to the Resume Parsing System! Let's get cracking!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define some handy data structures
typedef struct {
    char* name;
    char* email;
    char* phone;
    char* skills;
    char* experience;
} Candidate;

typedef struct {
    char* keyword;
    int count;
} KeywordMatch;

// Helper function to allocate memory for a string
char* str_alloc(const char* str) {
    char* new_str = malloc(strlen(str) + 1);
    strcpy(new_str, str);
    return new_str;
}

// Helper function to compare keyword matches
int keyword_match_compare(const void* a, const void* b) {
    KeywordMatch* match1 = (KeywordMatch*) a;
    KeywordMatch* match2 = (KeywordMatch*) b;
    return match2->count - match1->count;
}

// Function to parse a resume file
Candidate parse_resume(const char* filename) {
    // Open the file
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Initialize the candidate struct
    Candidate candidate;
    candidate.name = NULL;
    candidate.email = NULL;
    candidate.phone = NULL;
    candidate.skills = NULL;
    candidate.experience = NULL;

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Parse the name
        if (strstr(line, "Name:")) {
            candidate.name = str_alloc(line + 6);
        }

        // Parse the email
        else if (strstr(line, "Email:")) {
            candidate.email = str_alloc(line + 7);
        }

        // Parse the phone
        else if (strstr(line, "Phone:")) {
            candidate.phone = str_alloc(line + 7);
        }

        // Parse the skills
        else if (strstr(line, "Skills:")) {
            candidate.skills = str_alloc(line + 8);
        }

        // Parse the experience
        else if (strstr(line, "Experience:")) {
            candidate.experience = str_alloc(line + 12);
        }
    }

    // Close the file
    fclose(fp);

    // Return the candidate struct
    return candidate;
}

// Function to match keywords in a resume
KeywordMatch* match_keywords(const Candidate* candidate, const char* keywords) {
    // Split the keywords into an array
    char* keywords_arr = strtok(keywords, ",");
    int num_keywords = 0;
    while (keywords_arr != NULL) {
        num_keywords++;
        keywords_arr = strtok(NULL, ",");
    }

    // Allocate memory for the keyword match array
    KeywordMatch* keyword_matches = malloc(sizeof(KeywordMatch) * num_keywords);

    // Match each keyword against the resume
    keywords_arr = strtok(keywords, ",");
    int i = 0;
    while (keywords_arr != NULL) {
        keyword_matches[i].keyword = str_alloc(keywords_arr);
        keyword_matches[i].count = 0;

        // Count the number of occurrences of the keyword in the resume
        char* found = strstr(candidate->skills, keywords_arr);
        while (found != NULL) {
            keyword_matches[i].count++;
            found = strstr(found + 1, keywords_arr);
        }

        found = strstr(candidate->experience, keywords_arr);
        while (found != NULL) {
            keyword_matches[i].count++;
            found = strstr(found + 1, keywords_arr);
        }

        i++;
        keywords_arr = strtok(NULL, ",");
    }

    // Sort the keyword matches by count in descending order
    qsort(keyword_matches, num_keywords, sizeof(KeywordMatch), keyword_match_compare);

    // Return the keyword match array
    return keyword_matches;
}

// Function to print a resume
void print_resume(const Candidate* candidate) {
    printf("Name: %s\n", candidate->name);
    printf("Email: %s\n", candidate->email);
    printf("Phone: %s\n", candidate->phone);
    printf("Skills: %s\n", candidate->skills);
    printf("Experience: %s\n", candidate->experience);
}

// Function to print keyword matches
void print_keyword_matches(const KeywordMatch* keyword_matches, int num_keywords) {
    for (int i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keyword_matches[i].keyword, keyword_matches[i].count);
    }
}

// Main function
int main() {
    // Parse the resume
    Candidate candidate = parse_resume("resume.txt");

    // Match the keywords
    KeywordMatch* keyword_matches = match_keywords(&candidate, "java,python,c++,javascript");

    // Print the resume
    print_resume(&candidate);

    // Print the keyword matches
    print_keyword_matches(keyword_matches, 3);

    // Free the memory allocated for the candidate and keyword matches
    free(candidate.name);
    free(candidate.email);
    free(candidate.phone);
    free(candidate.skills);
    free(candidate.experience);
    for (int i = 0; i < 3; i++) {
        free(keyword_matches[i].keyword);
    }
    free(keyword_matches);

    return 0;
}