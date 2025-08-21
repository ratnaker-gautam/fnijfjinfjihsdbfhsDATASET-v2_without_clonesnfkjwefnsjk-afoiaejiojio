//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Bayesian spam detection model
typedef struct {
    double prior;  // Probability of an email being spam
    double ph;     // Probability of a word occurring in a spam email
    double pb;     // Probability of a word occurring in a benign email
    double alpha;  // Laplace smoothing parameter
} BayesModel;

// Initialize the Bayesian model
void init_model(BayesModel *model, double prior, double ph, double pb, double alpha) {
    model->prior = prior;
    model->ph = ph;
    model->pb = pb;
    model->alpha = alpha;
}

// Calculate the log probability of an email being spam
double log_spam_prob(BayesModel *model, const char *email) {
    char *word;
    double log_prob = log(model->prior);

    while ((word = strtok(email, " ")) != NULL) {
        double prob = log(model->ph * model->alpha / (model->ph * model->alpha + model->pb * (1 - model->alpha)));
        log_prob += prob;
    }

    return log_prob;
}

// Calculate the log probability of an email being benign
double log_benign_prob(BayesModel *model, const char *email) {
    char *word;
    double log_prob = log(1 - model->prior);

    while ((word = strtok(email, " ")) != NULL) {
        double prob = log(model->pb * model->alpha / (model->pb * model->alpha + model->ph * (1 - model->alpha)));
        log_prob += prob;
    }

    return log_prob;
}

// Classify an email as spam or benign
int classify_email(BayesModel *model, const char *email) {
    double spam_prob = log_spam_prob(model, email);
    double benign_prob = log_benign_prob(model, email);

    return spam_prob > benign_prob;
}

// Train the Bayesian model on a dataset of labeled emails
void train_model(BayesModel *model, const char *dataset_file) {
    FILE *fp = fopen(dataset_file, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening dataset file\n");
        return;
    }

    char *line;
    int num_spam = 0;
    int num_benign = 0;
    int num_words = 0;
    double word_freq[100000];
    memset(word_freq, 0, sizeof(word_freq));

    while ((line = fgets(line, 1000, fp)) != NULL) {
        char *label = strtok(line, " ");
        char *email = strtok(NULL, "\n");

        int is_spam = strcmp(label, "spam") == 0;
        if (is_spam) {
            num_spam++;
        } else {
            num_benign++;
        }

        char *word;
        while ((word = strtok(email, " ")) != NULL) {
            num_words++;
            word_freq[num_words]++;
        }
    }

    fclose(fp);

    model->prior = (double)num_spam / (num_spam + num_benign);
    model->ph = 0;
    model->pb = 0;

    for (int i = 1; i <= num_words; i++) {
        double freq = word_freq[i];
        model->ph += freq / (num_spam + num_words * model->alpha);
        model->pb += freq / (num_benign + num_words * model->alpha);
    }
}

// Load the Bayesian model from a file
void load_model(BayesModel *model, const char *model_file) {
    FILE *fp = fopen(model_file, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening model file\n");
        return;
    }

    fscanf(fp, "%lf", &model->prior);
    fscanf(fp, "%lf", &model->ph);
    fscanf(fp, "%lf", &model->pb);
    fscanf(fp, "%lf", &model->alpha);

    fclose(fp);
}

// Save the Bayesian model to a file
void save_model(BayesModel *model, const char *model_file) {
    FILE *fp = fopen(model_file, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error opening model file\n");
        return;
    }

    fprintf(fp, "%.12lf\n", model->prior);
    fprintf(fp, "%.12lf\n", model->ph);
    fprintf(fp, "%.12lf\n", model->pb);
    fprintf(fp, "%.12lf\n", model->alpha);

    fclose(fp);
}

// Test the Bayesian model on a dataset of labeled emails
void test_model(BayesModel *model, const char *dataset_file) {
    FILE *fp = fopen(dataset_file, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening dataset file\n");
        return;
    }

    char *line;
    int num_correct = 0;
    int num_total = 0;

    while ((line = fgets(line, 1000, fp)) != NULL) {
        char *label = strtok(line, " ");
        char *email = strtok(NULL, "\n");

        int is_spam = strcmp(label, "spam") == 0;
        int predicted_spam = classify_email(model, email);

        if (is_spam == predicted_spam) {
            num_correct++;
        }

        num_total++;
    }

    fclose(fp);

    double accuracy = (double)num_correct / num_total;
    printf("Accuracy: %.2f%%\n", accuracy * 100);
}

int main() {
    // Initialize the Bayesian model
    BayesModel model;
    init_model(&model, 0.5, 0.01, 0.01, 0.1);

    // Train the Bayesian model on a dataset of labeled emails
    train_model(&model, "dataset.txt");

    // Test the Bayesian model on a dataset of labeled emails
    test_model(&model, "testset.txt");

    // Save the Bayesian model to a file
    save_model(&model, "model.txt");

    // Load the Bayesian model from a file
    load_model(&model, "model.txt");

    // Classify an email as spam or benign
    int is_spam = classify_email(&model, "This is a spam email");
    if (is_spam) {
        printf("The email is spam.\n");
    } else {
        printf("The email is benign.\n");
    }

    return 0;
}