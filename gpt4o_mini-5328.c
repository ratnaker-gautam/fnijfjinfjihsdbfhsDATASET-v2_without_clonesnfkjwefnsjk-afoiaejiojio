//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Wzrd {
    char *chrm;
    struct Wzrd *nx;
} Wzrd;

Wzrd* incantation(char *sp) {
    Wzrd *mstr = (Wzrd *)malloc(sizeof(Wzrd));
    if (!mstr) return NULL;
    mstr->chrm = (char *)malloc(strlen(sp) + 1);
    if (!mstr->chrm) {
        free(mstr);
        return NULL;
    }
    strcpy(mstr->chrm, sp);
    mstr->nx = NULL;
    return mstr;
}

void conjure(Wzrd *root) {
    Wzrd *ptr = root;
    while (ptr != NULL) {
        printf("Spell: %s\n", ptr->chrm);
        ptr = ptr->nx;
    }
}

void obliterate(Wzrd *root) {
    Wzrd *tmp;
    while (root != NULL) {
        tmp = root;
        root = root->nx;
        free(tmp->chrm);
        free(tmp);
    }
}

int main() {
    Wzrd *grimoire = NULL;
    Wzrd *tail = NULL;
    char incant[128];
    int i = 0;
    
    while (1) {
        printf("Wizard's spell (type 'exit' to terminate): ");
        fgets(incant, sizeof(incant), stdin);
        incant[strcspn(incant, "\n")] = 0; // remove newline

        if (strcmp(incant, "exit") == 0) break;
        
        Wzrd *newSpell = incantation(incant);
        if (!newSpell) {
            printf("Out of memory! Unable to store the spell.\n");
            break;
        }
        
        if (grimoire == NULL) {
            grimoire = newSpell;
            tail = newSpell;
        } else {
            tail->nx = newSpell;
            tail = newSpell;
        }
        
        printf("Spell '%s' learned!\n", incant);
    }

    printf("Spells collected:\n");
    conjure(grimoire);
    obliterate(grimoire);
    
    return 0;
}