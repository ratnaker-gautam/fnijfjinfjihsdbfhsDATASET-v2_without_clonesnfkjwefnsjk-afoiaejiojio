//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SECTIONS 5
#define MAX_CANDIDATES 100

typedef struct {
    char name[50];
    char email[100];
    char phone[15];
    char skills[200];
} Candidate;

typedef struct {
    Candidate candidates[MAX_CANDIDATES];
    int candidate_count;
} ResumeParser;

// Function prototypes
void initializeParser(ResumeParser* parser);
void parseResume(const char* filename, ResumeParser* parser);
void displayCandidates(const ResumeParser* parser);
void cleanNewLine(char* str);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    ResumeParser parser;
    initializeParser(&parser);
    
    parseResume(argv[1], &parser);
    displayCandidates(&parser);
    
    return EXIT_SUCCESS;
}

void initializeParser(ResumeParser* parser) {
    parser->candidate_count = 0;
    memset(parser->candidates, 0, sizeof(parser->candidates));
}

void parseResume(const char* filename, ResumeParser* parser) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        cleanNewLine(line);
        if (parser->candidate_count >= MAX_CANDIDATES) {
            fprintf(stderr, "Maximum candidate limit reached!\n");
            break;
        }
        
        if (strstr(line, "Name:")) {
            strncpy(parser->candidates[parser->candidate_count].name, line + 5, sizeof(parser->candidates[parser->candidate_count].name) - 1);
        } else if (strstr(line, "Email:")) {
            strncpy(parser->candidates[parser->candidate_count].email, line + 6, sizeof(parser->candidates[parser->candidate_count].email) - 1);
        } else if (strstr(line, "Phone:")) {
            strncpy(parser->candidates[parser->candidate_count].phone, line + 6, sizeof(parser->candidates[parser->candidate_count].phone) - 1);
        } else if (strstr(line, "Skills:")) {
            strncpy(parser->candidates[parser->candidate_count].skills, line + 7, sizeof(parser->candidates[parser->candidate_count].skills) - 1);
            parser->candidate_count++;
        }
    }

    fclose(file);
}

void displayCandidates(const ResumeParser* parser) {
    printf("Candidate List:\n");
    for (int i = 0; i < parser->candidate_count; i++) {
        printf("Name: %s\n", parser->candidates[i].name);
        printf("Email: %s\n", parser->candidates[i].email);
        printf("Phone: %s\n", parser->candidates[i].phone);
        printf("Skills: %s\n\n", parser->candidates[i].skills);
    }
}

void cleanNewLine(char* str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}