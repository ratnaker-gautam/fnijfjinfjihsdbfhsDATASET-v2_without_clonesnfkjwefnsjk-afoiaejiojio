//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    char phone[12];
    char email[50];
    char address[100];
} Resume;

Resume parse_resume(char* resume) {
    Resume new_resume;
    int len = strlen(resume);
    int i = 0;
    while (i < len) {
        if (resume[i] == '\n' || resume[i] == '\r') {
            i++;
            continue;
        }
        if (resume[i] == '(') {
            int start = i;
            while (resume[i]!= ')') {
                i++;
            }
            int end = i;
            int len = end - start + 1;
            strncpy(new_resume.name, resume + start, len);
            i += len;
        } else if (resume[i] == '<') {
            int start = i;
            while (resume[i]!= '>') {
                i++;
            }
            int end = i;
            int len = end - start + 1;
            strncpy(new_resume.phone, resume + start, len);
            i += len;
        } else if (resume[i] == '@') {
            int start = i;
            while (resume[i]!= '>') {
                i++;
            }
            int end = i;
            int len = end - start + 1;
            strncpy(new_resume.email, resume + start, len);
            i += len;
        } else if (resume[i] == '-') {
            int start = i;
            while (resume[i]!= '-') {
                i++;
            }
            int end = i;
            int len = end - start + 1;
            strncpy(new_resume.address, resume + start, len);
            i += len;
        } else {
            i++;
        }
    }
    return new_resume;
}

int main() {
    char resume[1000] = "John Doe\n(123) 456-7890\njohn.doe@example.com\n123 Main St, Anytown, USA";
    Resume parsed_resume = parse_resume(resume);
    printf("Name: %s\nPhone: %s\nEmail: %s\nAddress: %s\n", parsed_resume.name, parsed_resume.phone, parsed_resume.email, parsed_resume.address);
    return 0;
}