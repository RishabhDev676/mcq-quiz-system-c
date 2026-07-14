#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_Q 200   // max number of questions
#define MAX_LEN 200 // max string length
#define SCORE_FILE "scores.txt"

struct Question {
    char question[MAX_LEN];
    char options[4][MAX_LEN];
    char correct;
    int level;
    char hint[MAX_LEN];
};

// ----------------- Load Questions -----------------
int loadQuestions(struct Question q[]) {
    FILE *fp;
    int count = 0;
    char line[MAX_LEN];
    int i;

    fp = fopen("questions.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open questions.txt\n");
        return 0;
    }

    while (!feof(fp) && count < MAX_Q) {
        // Question
        if (fgets(q[count].question, sizeof(q[count].question), fp) == NULL)
            break;

        // Options
        for (i = 0; i < 4; i++) {
            if (fgets(q[count].options[i], sizeof(q[count].options[i]), fp) == NULL)
                break;
        }

        // Correct answer
        if (fgets(line, sizeof(line), fp) == NULL) break;
        q[count].correct = line[0];

        // Level
        if (fgets(line, sizeof(line), fp) == NULL) break;
        q[count].level = atoi(line);

        // Hint
        if (fgets(q[count].hint, sizeof(q[count].hint), fp) == NULL) break;

        // Skip blank line
        fgets(line, sizeof(line), fp);

        count++;
    }

    fclose(fp);
    return count;
}

// ----------------- Shuffle Questions -----------------
void shuffle(struct Question q[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        struct Question temp = q[i];
        q[i] = q[j];
        q[j] = temp;
    }
}

// ----------------- Play a Level -----------------
int playLevel(struct Question q[], int total, int level, int *levelQ) {
    int score = 0;
    char ans;
    int count = 0;
    int wrongStreak = 0; // for level 3
    int wrongCount = 0;  // total wrong answers in this level

    printf("\n--- LEVEL %d ---\n", level);

    // Count how many questions exist in this level
    int totalInLevel = 0;
    for (int i = 0; i < total; i++) {
        if (q[i].level == level) totalInLevel++;
    }
    *levelQ = totalInLevel;

    // 🔹 If no questions, return immediately
    if (totalInLevel == 0) {
        printf("\nNo questions in Level %d.\n", level);
        return 0;
    }

    for (int i = 0; i < total; i++) {
        if (q[i].level == level) {
            printf("\nQ%d: %s", count + 1, q[i].question);
            printf("%s", q[i].options[0]);
            printf("%s", q[i].options[1]);
            printf("%s", q[i].options[2]);
            printf("%s", q[i].options[3]);

            printf("Do you want a hint? (y/n): ");
            char useHint;
            scanf(" %c", &useHint);
            if (useHint == 'y' || useHint == 'Y') {
                printf("%s", q[i].hint);
            }

            printf("Your answer (a/b/c/d): ");
            scanf(" %c", &ans);

            if (ans == q[i].correct) {
                printf("Correct!\n");
                score++;
                wrongStreak = 0; // reset streak
            } 
            else {
                printf("Wrong! Correct answer: %c\n", q[i].correct);
                wrongCount++;

                // Negative marking in Level 2 & 3
                if (level == 2 || level == 3) {
                    score--;
                    printf("Penalty: -1 point\n");
                }

                // Level 3 special rule: 2 consecutive wrongs = out
                if (level == 3) {
                    wrongStreak++;
                    if (wrongStreak == 1) {
                        printf("Warning: One more wrong in a row will end the game!\n");
                    }
                    if (wrongStreak == 2) {
                        printf("\nTwo consecutive wrong answers! Game Over.\n");
                        return score;
                    }
                }

                // Dynamic warning for Level 1 & 2
                if (level == 1 || level == 2) {
                    int allowedWrong = totalInLevel / 2;
                    if (wrongCount == allowedWrong) {
                        printf("Warning: You are very close to failing this level! One more wrong will drop you below 50%%.\n");
                    }
                }
            }

            count++;
        }
    }

    printf("\nLevel %d Score: %d/%d\n", level, score, totalInLevel);
    return score;
}


// ----------------- High Score -----------------
void saveScore(const char *player, int score, int maxScore) {
    FILE *f = fopen(SCORE_FILE, "a");
    if (f == NULL) return;
    fprintf(f, "%s %d/%d\n", player, score, maxScore);
    fclose(f);
}

void showHighScores() {
    FILE *f = fopen(SCORE_FILE, "r");
    if (f == NULL) {
        printf("No scores recorded yet.\n");
        return;
    }
    printf("\n====== High Scores ======\n");
    char line[100];
    while (fgets(line, sizeof(line), f)) {
        printf("%s", line);
    }
    printf("=========================\n");
    fclose(f);
}

// ----------------- Game Flow -----------------
void gameFlow() {
    struct Question questions[MAX_Q];
    int totalQuestions = loadQuestions(questions);

    if (totalQuestions == 0) {
        printf("No questions loaded. Exiting...\n");
        return;
    }

    shuffle(questions, totalQuestions);

    char player[50];
    printf("Enter your name: ");
    scanf(" %[^\n]", player);

    int totalScore = 0;
    int maxScore = 0;
    int level = 1, score, levelQ;
    float percentage;

    printf("==========================================\n");
    printf("       Welcome to Dynamic Quiz Game  \n");
    printf("==========================================\n");

    while (1) {
        score = playLevel(questions, totalQuestions, level, &levelQ);

        if (levelQ == 0) break;  // no more questions in this level

        totalScore += score;
        maxScore += levelQ;

        // Unlock rule = 50% correct
        percentage = (levelQ > 0) ? (score * 100.0 / levelQ) : 0;

        if (percentage >= 50.0) {
            printf("\nCongrats! You unlocked Level %d\n", level + 1);
            level++;
        } 
        else {
            printf("\nYou scored below 50%% in Level %d. \nGame Over.\n", level);
            break;
        }
    }

    printf("\n=====================================\n");
    printf(" %s, Your Final Score = %d out of %d\n", player, totalScore, maxScore);
    printf(" Thanks for playing!\n");
    printf("=====================================\n");

    saveScore(player, totalScore, maxScore);
    showHighScores();
}

// ----------------- Main -----------------
int main() {
    srand(time(NULL)); // ensures the questions get shuffled differently each time

    char choice;
    do {
        gameFlow();
        printf("\nDo you want to play again? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');

    printf("\nGoodbye!\n");
    return 0;
}