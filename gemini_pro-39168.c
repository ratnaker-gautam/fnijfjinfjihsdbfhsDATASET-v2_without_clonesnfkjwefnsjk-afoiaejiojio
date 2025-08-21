//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: Donald Knuth
/*  This ethereal missive, in homage to the Magister of TeX,
    seeks to demonstrate the arcane mysteries of log file analysis,
    while adhering to the rigorous canons of Knuthian coding.

    May it serve as a testament to the indomitable spirit of
    human ingenuity, and as a beacon of inspiration to all
    who seek to unravel the enigmas of data.  */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTS  1024  /*  A myriad of entities  */
#define MAX_COLS    64  /*  A legion of columns    */
#define MAX_ROWS    64  /*  A cohort of rows      */

typedef struct {
    char*   name;        /*  The entity's nomenclature  */
    char*   cols[MAX_COLS];  /*  An array of columns       */
    int     num_cols;     /*  The number of columns     */
} entity_t;

typedef struct {
    entity_t*    ents[MAX_ENTS];  /*  An array of entities      */
    int         num_ents;       /*  The number of entities     */
} log_t;

log_t*  log_new(void) {
    log_t*  log;

    log = malloc(sizeof(log_t));
    if (log == NULL) {
        return NULL;
    }

    log->num_ents = 0;
    return log;
}

int  log_add_ent(log_t*  log, entity_t*  ent) {
    if (log->num_ents >= MAX_ENTS) {
        return 0;
    }

    log->ents[log->num_ents] = ent;
    log->num_ents++;
    return 1;
}

entity_t*  entity_new(const char*  name) {
    entity_t*  ent;

    ent = malloc(sizeof(entity_t));
    if (ent == NULL) {
        return NULL;
    }

    ent->name = strdup(name);
    if (ent->name == NULL) {
        free(ent);
        return NULL;
    }

    ent->num_cols = 0;
    return ent;
}

int  entity_add_col(entity_t*  ent, const char*  col) {
    if (ent->num_cols >= MAX_COLS) {
        return 0;
    }

    ent->cols[ent->num_cols] = strdup(col);
    if (ent->cols[ent->num_cols] == NULL) {
        return 0;
    }

    ent->num_cols++;
    return 1;
}

void  log_free(log_t*  log) {
    int  i;

    for (i = 0; i < log->num_ents; i++) {
        entity_free(log->ents[i]);
    }

    free(log);
}

void  entity_free(entity_t*  ent) {
    int  i;

    free(ent->name);
    for (i = 0; i < ent->num_cols; i++) {
        free(ent->cols[i]);
    }

    free(ent);
}

int  log_print(log_t*  log) {
    int  i, j;

    for (i = 0; i < log->num_ents; i++) {
        entity_t*  ent = log->ents[i];

        printf("%s: ", ent->name);
        for (j = 0; j < ent->num_cols; j++) {
            if (j > 0) {
                printf(", ");
            }

            printf("%s", ent->cols[j]);
        }

        printf("\n");
    }

    return 0;
}

int  main(void) {
    log_t*  log;
    entity_t*  ent;

    log = log_new();
    if (log == NULL) {
        return 1;
    }

    ent = entity_new("entity_a");
    if (ent == NULL) {
        log_free(log);
        return 1;
    }

    if (!entity_add_col(ent, "col_a1")) {
        entity_free(ent);
        log_free(log);
        return 1;
    }

    if (!entity_add_col(ent, "col_a2")) {
        entity_free(ent);
        log_free(log);
        return 1;
    }

    if (!log_add_ent(log, ent)) {
        log_free(log);
        return 1;
    }

    ent = entity_new("entity_b");
    if (ent == NULL) {
        log_free(log);
        return 1;
    }

    if (!entity_add_col(ent, "col_b1")) {
        entity_free(ent);
        log_free(log);
        return 1;
    }

    if (!log_add_ent(log, ent)) {
        log_free(log);
        return 1;
    }

    log_print(log);
    log_free(log);
    return 0;
}