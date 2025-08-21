//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024

int main() {
    // Define the regular expressions for spam detection
    const char *spam_regex[] = {
        "^.*(free|win|money|click).*",
        "^.*(urgent|important|exclusive).*",
        "^.*(offer|deal|discount).*",
        "^.*(limited time|act now).*",
        "^.*(make money|get rich quick).*",
        "^.*(no strings attached|no catch).*",
        "^.*(100% guaranteed|risk-free).*",
        "^.*(click here|visit our website).*",
        "^.*(unsubscribe|remove me).*",
        "^.*(phishing|scam|fraud).*",
        "^.*(virus|malware|spyware).*",
        "^.*(password|login|account).*",
        "^.*(clickbait|sensationalized|click here for more).*",
        "^.*(all caps or excessive exclamation points).*",
        "^.*(typos or grammatical errors).*",
        "^.*(badly formatted or unprofessional).*",
        "^.*(suspicious links or attachments).*",
        "^.*(asking for personal information).*",
        "^.*(impersonating a legitimate organization).*",
        "^.*(promoting unrealistic or illegal activities).*",
    };
    const int num_spam_regex = sizeof(spam_regex) / sizeof(spam_regex[0]);

    // Define the regular expressions for ham detection
    const char *ham_regex[] = {
        "^.*(thank you|appreciation|support).*",
        "^.*(updates|news|announcements).*",
        "^.*(events|meetups|conferences).*",
        "^.*(job openings|career opportunities).*",
        "^.*(promotions|discounts|coupons).*",
        "^.*(product launches|new features).*",
        "^.*(company news|financial results).*",
        "^.*(industry trends|research reports).*",
        "^.*(personal updates|social media posts).*",
        "^.*(invitations|greetings|well wishes).*",
        "^.*(reminders|notifications|alerts).*",
        "^.*(support requests|customer service).*",
        "^.*(billing|invoices|payments).*",
        "^.*(shipping|delivery|tracking).*",
        "^.*(legal notices|privacy policies).*",
        "^.*(terms of service|user agreements).*",
    };
    const int num_ham_regex = sizeof(ham_regex) / sizeof(ham_regex[0]);

    // Compile the regular expressions
    regex_t spam_regex_compiled[num_spam_regex];
    regex_t ham_regex_compiled[num_ham_regex];
    for (int i = 0; i < num_spam_regex; i++) {
        if (regcomp(&spam_regex_compiled[i], spam_regex[i], REG_ICASE | REG_EXTENDED) != 0) {
            fprintf(stderr, "Error compiling spam regex: %s\n", spam_regex[i]);
            return EXIT_FAILURE;
        }
    }
    for (int i = 0; i < num_ham_regex; i++) {
        if (regcomp(&ham_regex_compiled[i], ham_regex[i], REG_ICASE | REG_EXTENDED) != 0) {
            fprintf(stderr, "Error compiling ham regex: %s\n", ham_regex[i]);
            return EXIT_FAILURE;
        }
    }

    // Read the input text
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin) != NULL) {
        // Remove any trailing newline characters
        line[strcspn(line, "\n")] = 0;

        // Initialize the spam and ham scores
        int spam_score = 0;
        int ham_score = 0;

        // Check if the line matches any of the spam regular expressions
        for (int i = 0; i < num_spam_regex; i++) {
            if (regexec(&spam_regex_compiled[i], line, 0, NULL, 0) == 0) {
                spam_score++;
            }
        }

        // Check if the line matches any of the ham regular expressions
        for (int i = 0; i < num_ham_regex; i++) {
            if (regexec(&ham_regex_compiled[i], line, 0, NULL, 0) == 0) {
                ham_score++;
            }
        }

        // Determine the spam probability
        double spam_probability = spam_score / (double)(spam_score + ham_score);

        // Print the spam probability
        printf("%f\n", spam_probability);
    }

    // Free the compiled regular expressions
    for (int i = 0; i < num_spam_regex; i++) {
        regfree(&spam_regex_compiled[i]);
    }
    for (int i = 0; i < num_ham_regex; i++) {
        regfree(&ham_regex_compiled[i]);
    }

    return EXIT_SUCCESS;
}