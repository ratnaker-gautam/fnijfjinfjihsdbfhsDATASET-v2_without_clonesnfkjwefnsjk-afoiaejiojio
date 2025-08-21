//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUF_SIZE 1024

char *words[] = {
    "aardvark",
    "abacus",
    "abbey",
    "abbot",
    "abdomen",
    "aberrant",
    "abhor",
    "abide",
    "ability",
    "abject",
    "ablaze",
    "able",
    "ablution",
    "abnormal",
    "aboard",
    "abode",
    "abolish",
    "abominable",
    "aboriginal",
    "abortion",
    "abound",
    "about",
    "above",
    "abrasive",
    "abrupt",
    "absence",
    "absent",
    "absolute",
    "absolve",
    "absorb",
    "absurd",
    "abundance",
    "abundant",
    "abuse",
    "abusive",
    "abut",
    "abyss",
    "academic",
    "academy",
    "accelerate",
    "accent",
    "accept",
    "acceptable",
    "access",
    "accessory",
    "accident",
    "acclaim",
    "accommodate",
    "accompaniment",
    "accompany",
    "accomplish",
    "accord",
    "accordingly",
    "account",
    "accountable",
    "accountant",
    "accounting",
    "accuracy",
    "accurate",
    "accursed",
    "accuse",
    "accused",
    "accusation",
    "accusatory",
    "accustom",
    "acerbic",
    "ache",
    "achieve",
    "achievement",
    "acid",
    "acidic",
    "acknowledge",
    "acknowledgment",
    "acme",
    "acorn",
    "acoustic",
    "acquaint",
    "acquaintance",
    "acquiesce",
    "acquire",
    "acquisition",
    "acquit",
    "acquittal",
    "acre",
    "acrid",
    "acrimonious",
    "acrobat",
    "acrobatic",
    "across",
    "act",
    "action",
    "activate",
    "active",
    "activist",
    "activity",
    "actor",
    "actress",
    "actual",
    "actuality",
    "actually",
    "actuate",
    "acupuncture",
    "acute",
    "adage",
    "adapt",
    "adaptable",
    "adaptation",
    "add",
    "addendum",
    "addict",
    "addiction",
    "addictive",
    "address",
    "adept",
    "adequate",
    "adhere",
    "adhesion",
    "adhesive",
    "adjacent",
    "adjective",
    "adjoin",
    "adjourn",
    "adjudge",
    "adjudicate",
    "adjunct",
    "adjust",
    "adjustment",
    "administer",
    "administration",
    "administrative",
    "administrator",
    "admirable",
    "admiral",
    "admiralty",
    "admire",
    "admirer",
    "admiration",
    "admissible",
    "admission",
    "admit",
    "admittance",
    "admonition",
    "ado",
    "adobe",
    "adopt",
    "adoption",
    "adorable",
    "adore",
    "adornment",
    "adrift",
    "adult",
    "adulterate",
    "adultery",
    "advance",
    "advanced",
    "advancement",
    "advantage",
    "advantageous",
    "adventure",
    "adventurer",
    "adventuresome",
    "adverb",
    "adversarial",
    "adversary",
    "adverse",
    "adversity",
    "advert",
    "advertise",
    "advertisement",
    "advertiser",
    "advertising",
    "advice",
    "advisable",
    "advise",
    "adviser",
    "advisory",
    "advocate",
    "advocacy",
    "adze",
    "affable",
    "affair",
    "affect",
    "affectation",
    "affection",
    "affectionate",
    "afferent",
    "affidavit",
    "affiliate",
    "affiliation",
    "affinity",
    "affirm",
    "affirmation",
    "affirmative",
    "affix",
    "afflict",
    "affliction",
    "affluent",
    "afford",
    "affordable",
    "affront",
    "afraid",
    "after",
    "aftermath",
    "afternoon",
    "afterthought",
    "afterward",
    "afterwards",
    "again",
    "against",
    "age",
    "aged",
    "agency",
    "agenda",
    "agent",
    "aggravate",
    "aggravation",
    "aggregate",
    "aggression",
    "aggressive",
    "aggressor",
    "aggrieve",
    "aghast",
    "agile",
    "agility",
    "agitate",
    "agitation",
    "agitator",
    "agonize",
    "agony",
    "agree",
    "agreeable",
    "agreement",
    "agricultural",
    "agriculture",
    "aground",
    "ahead",
    "aid",
    "aide",
    "ail",
    "ailment",
    "aim",
    "air",
    "aircraft",
    "airfield",
    "airlift",
    "airline",
    "airmail",
    "airman",
    "airplane",
    "airport",
    "airship",
    "airsick",
    "airspace",
    "airtight",
    "airway",
    "aisle",
    "alarm",
    "alarmist",
    "album",
    "alcohol",
    "alcoholic",
    "alcoholism"
};

int main(void) {
    char buf[BUF_SIZE];
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    int errors, words_typed, characters_typed;
    clock_t start, end;
    double time_taken;

    printf("Welcome to the Typing Speed Test!\n\n");
    printf("Instructions:\n");
    printf("1. Type the following words as accurately and quickly as possible.\n");
    printf("2. Press Enter when you are finished.\n\n");

    for (i = 0; i < 100; i++) {
        printf("%s ", words[i]);
    }

    printf("\n\nPress any key to begin...");
    getchar();

    start = clock();

    fgets(buf, BUF_SIZE, stdin);

    end = clock();

    time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    words_typed = 0;
    characters_typed = 0;
    errors = 0;

    for (i = 0; i < strlen(buf); i++) {
        if (buf[i] == ' ') {
            words_typed++;
        } else {
            characters_typed++;
        }
    }

    for (i = 0; i < words_typed; i++) {
        for (j = 0; j < 100; j++) {
            if (strcmp(words[j], buf + i * (strlen(words[j]) + 1)) == 0) {
                break;
            }
        }

        if (j == 100) {
            errors++;
        }
    }

    printf("\n\nResults:\n");
    printf("Words typed: %d\n", words_typed);
    printf("Characters typed: %d\n", characters_typed);
    printf("Errors: %d\n", errors);
    printf("Time taken: %.2f seconds\n", time_taken);

    return 0;
}