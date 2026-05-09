#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include <string.h>   
#include <ctype.h>    

void toLowerStr(char *s) {
    for(int i = 0; s[i]; i++) {
        s[i] = (char)tolower(s[i]);
    }
}


int parseChoice(char input[]) {
    toLowerStr(input);

    if(strcmp(input, "1") == 0 || strcmp(input, "rock") == 0)
        return 0;
    if(strcmp(input, "2") == 0 || strcmp(input, "paper") == 0)
        return 1;
    if(strcmp(input, "3") == 0 || strcmp(input, "scissor") == 0 || strcmp(input, "scissors") == 0)
        return 2;

    return -1;  
}
void playGame(User *u) {
    int rounds;
    printf("Enter number of rounds (3 or 5): ");
    scanf("%d", &rounds);

    int score = 0;
    int user, computer;

    char *choices[] = {"Rock", "Paper", "Scissor"};

    for(int i = 1; i <= rounds; i++) {
        printf("\nRound %d\n", i);

        
        char input[20];
        printf("1.Rock 2.Paper 3.Scissor: ");
        scanf("%s", input);

        user = parseChoice(input);

if(user == -1) {
    printf("Invalid input! Enter 1/2/3 or Rock/Paper/Scissor\n");
    i--;   
    continue;
}
        computer = rand() % 3;

        printf("You: %s | Computer: %s\n",
               choices[user], choices[computer]);

        if(user == computer) {
            printf("Draw\n");
        }
        else if((user == 0 && computer == 2) ||
                (user == 1 && computer == 0) ||
                (user == 2 && computer == 1)) {
            printf("You Win\n");
            score++;
        }
        else {
            printf("You Lose\n");
        }
    }

    printf("\nGame Score: %d\n", score);

    
    u->totalGames += 1;
    u->totalScore += score;
}