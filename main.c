#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "user.h"
#include "game.h"
void showLeaderboard();



int main() {
    srand(time(0));

    char username[50];
    printf("Enter username: ");
    scanf("%s", username);

     User *u = (User*) malloc(sizeof(User));

    if(u == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    *u = login(username);

    int choice;

    do {
        printf("\n=================================\n");
        printf("   ROCK PAPER SCISSORS GAME\n");
        printf("=================================\n");
        printf("1. Start Game\n");

        printf("2. View Rules\n");
        
        printf("3. View Leaderboard\n");

        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1: {
                char again;
                do {
                    playGame(u);

                    printf("\nDo you want to play again? (y/n): ");
                    scanf(" %c", &again);

                } while(again == 'y' || again == 'Y');
                break;
            }

            case 2:
                printf("\n========== GAME RULES ==========\n");
                printf("1. Rock beats Scissor\n");
                printf("2. Scissor beats Paper\n");
                printf("3. Paper beats Rock\n");
                printf("4. Enter 1/2/3 or Rock/Paper/Scissor\n");
                printf("================================\n");
                break;

            case 3:
                  showLeaderboard();
                  break;

            case 4:
                  printf("\nSaving data and exiting the game...\n");
                  break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 4);

    saveUser(*u);   

    free(u);        

    printf("Thank you for playing!\n");

    return 0;
}