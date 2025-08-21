//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: shape shifting
#define SHAPESHIFT_MAGIC 0xDEADBEEF

typedef struct {
    char seq[101];
    int len;
} genome_t;

typedef struct {
    genome_t genome;
    int shape;
} entity_t;

#define SHAPE_SPHERE 0
#define SHAPE_CYLINDER 1
#define SHAPE_CONE 2

#define SHAPE_MUTATION_RATE 0.01

void mutate(genome_t *genome) {
    int i, rand_num;

    rand_num = rand() % 100;
    if (rand_num < SHAPE_MUTATION_RATE * 100) {
        i = rand() % genome->len;
        genome->seq[i] = (genome->seq[i] == 'A' ? 'T' : 'A');
    }
}

void simulate_genome(entity_t *entity) {
    int i;

    if (entity->shape == SHAPE_SPHERE) {
        for (i = 0; i < entity->genome.len; i++) {
            printf("%c", entity->genome.seq[i]);
        }
        printf(" is a sphere.\n");
    } else if (entity->shape == SHAPE_CYLINDER) {
        for (i = 0; i < entity->genome.len; i++) {
            printf("%c", entity->genome.seq[i]);
        }
        printf(" is a cylinder.\n");
    } else if (entity->shape == SHAPE_CONE) {
        for (i = 0; i < entity->genome.len; i++) {
            printf("%c", entity->genome.seq[i]);
        }
        printf(" is a cone.\n");
    }

    mutate(&entity->genome);
}

int main() {
    int i, rand_num;
    entity_t entity;
    genome_t genome;

    srand(SHAPESHIFT_MAGIC);

    genome.len = rand() % 51 + 50;
    strncpy(genome.seq, "", genome.len);

    for (i = 0; i < genome.len; i++) {
        genome.seq[i] = rand() % 3 + 'A';
    }

    entity.genome = genome;
    entity.shape = SHAPE_SPHERE;

    for (i = 0; i < 10; i++) {
        simulate_genome(&entity);
    }

    free(entity.genome.seq);

    return 0;
}