#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// --- Constants & Structures ---
#define TOTAL_QUESTIONS 20
#define FILENAME "leaderboard.txt"

typedef struct {
    char question[256];
    char options[4][100];
    char correctOption; // 'A', 'B', 'C', or 'D'
} Question;

typedef struct {
    char name[50];
    int score;
} Player;

// --- Function Prototypes ---
void playQuiz();
void showLeaderboard();
void saveScore(char *name, int score);
void displayMenu();

// We initialize this array with 20 GK questions
Question questions[TOTAL_QUESTIONS] = {
    {"Which planet is known as the Red Planet?", {"Earth", "Mars", "Jupiter", "Venus"}, 'B'},
    {"Who wrote 'Romeo and Juliet'?", {"Charles Dickens", "Jane Austen", "William Shakespeare", "Mark Twain"}, 'C'},
    {"What is the capital of Japan?", {"Seoul", "Beijing", "Tokyo", "Bangkok"}, 'C'},
    {"Which element has the chemical symbol 'O'?", {"Gold", "Oxygen", "Osmium", "Olive"}, 'B'},
    {"How many continents are there on Earth?", {"5", "6", "7", "8"}, 'C'},
    {"Which is the largest ocean on Earth?", {"Atlantic", "Indian", "Arctic", "Pacific"}, 'D'},
    {"Who painted the Mona Lisa?", {"Van Gogh", "Picasso", "Leonardo da Vinci", "Rembrandt"}, 'C'},
    {"In which year did the Titanic sink?", {"1912", "1905", "1920", "1898"}, 'A'},
    {"What is the hardest natural substance on Earth?", {"Gold", "Iron", "Diamond", "Platinum"}, 'C'},
    {"Which country is famous for the Great Barrier Reef?", {"Brazil", "Australia", "India", "South Africa"}, 'B'},
    {"What is the square root of 64?", {"6", "7", "8", "9"}, 'C'},
    {"Which is the smallest country in the world?", {"Monaco", "Vatican City", "Malta", "San Marino"}, 'B'},
    {"What is the currency of the United Kingdom?", {"Dollar", "Euro", "Yen", "Pound Sterling"}, 'D'},
    {"Who was the first person to step on the Moon?", {"Yuri Gagarin", "Buzz Aldrin", "Neil Armstrong", "Michael Collins"}, 'C'},
    {"Which organ pumps blood throughout the human body?", {"Brain", "Lungs", "Kidney", "Heart"}, 'D'},
    {"What is the freezing point of water?", {"0°C", "100°C", "-10°C", "10°C"}, 'A'},
    {"Which is the fastest land animal?", {"Lion", "Cheetah", "Horse", "Leopard"}, 'B'},
    {"How many days are there in a leap year?", {"365", "366", "364", "360"}, 'B'},
    {"Which gas do plants absorb from the atmosphere?", {"Oxygen", "Carbon Dioxide", "Nitrogen", "Hydrogen"}, 'B'},
    {"What is the capital of France?", {"Berlin", "Madrid", "Rome", "Paris"}, 'D'}
};

// --- Main Function ---
int main() {
    int choice;
    
    while(1) {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            // Clear input buffer if user enters non-number
            while(getchar() != '\n'); 
            choice = 0;
        }

        switch(choice) {
            case 1:
                playQuiz();
                break;
            case 2:
                showLeaderboard();
                break;
            case 3:
                printf("\nExiting Application. Goodbye!\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please enter 1, 2, or 3.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n====================================\n");
    printf("     ULTIMATE GK QUIZ APPLICATION    \n");
    printf("====================================\n");
    printf("1. Play Quiz\n");
    printf("2. View Leaderboard\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
}

void playQuiz() {
    char playerName[50];
    int score = 0;
    char answer;

    printf("\n--- STARTING QUIZ ---\n");
    printf("Enter your name: ");
    scanf("%s", playerName); t

    printf("\nHello %s! Here are your 20 questions.\n", playerName);

    for (int i = 0; i < TOTAL_QUESTIONS; i++) {
        printf("\nQ%d: %s\n", i + 1, questions[i].question);
        printf("A. %s\n", questions[i].options[0]);
        printf("B. %s\n", questions[i].options[1]);
        printf("C. %s\n", questions[i].options[2]);
        printf("D. %s\n", questions[i].options[3]);
        
        printf("Your Answer (A/B/C/D): ");
        scanf(" %c", &answer); 
        answer = toupper(answer);

        if (answer == questions[i].correctOption) {
            printf(">> Correct!\n");
            score++;
        } else {
            printf(">> Wrong! The correct answer was %c.\n", questions[i].correctOption);
        }
    }

    printf("\n--- QUIZ FINISHED ---\n");
    printf("Name: %s\n", playerName);
    printf("Score: %d / %d\n", score, TOTAL_QUESTIONS);
    
    saveScore(playerName, score);
}

void saveScore(char *name, int score) {
    FILE *fp = fopen(FILENAME, "a");
    if (fp == NULL) {
        printf("Error: Could not save score to file.\n");
        return;
    }
    fprintf(fp, "%s %d\n", name, score);
    fclose(fp);
    printf(">> Score saved to Leaderboard!\n");
}

void showLeaderboard() {
    FILE *fp = fopen(FILENAME, "r");
    Player players[100]; 
    int count = 0;

    if (fp == NULL) {
        printf("\nNo leaderboard found yet. Play the game to create one!\n");
        return;
    }

   
    while (fscanf(fp, "%s %d", players[count].name, &players[count].score) != EOF) {
        count++;
        if (count >= 100) break; 
    }
    fclose(fp);

    // Sort players by score 
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (players[j].score < players[j+1].score) {
                // Swap struct variables
                Player temp = players[j];
                players[j] = players[j+1];
                players[j+1] = temp;
            }
        }
    }

    printf("\n====================================\n");
    printf("          LEADERBOARD (Top Scores)   \n");
    printf("====================================\n");
    printf("%-20s %s\n", "Name", "Score");
    printf("------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-20s %d\n", players[i].name, players[i].score);
    }
    printf("====================================\n");
}