#include <stdio.h>
#include "user.h"

void showLeaderboard() {
    FILE *fp = fopen("users.txt", "r");

    if(fp == NULL) {
        printf("\nNo user data found.\n");
        return;
    }

    User users[100];
    int count = 0;

    
    while(fscanf(fp, "%s %d %d",
                 users[count].username,
                 &users[count].totalGames,
                 &users[count].totalScore) != EOF) {
        count++;
    }

    fclose(fp);

    if(count == 0) {
        printf("\nNo users to display.\n");
        return;
    }

    
    for(int i = 0; i < count - 1; i++) {
        for(int j = i + 1; j < count; j++) {
            if(users[j].totalScore > users[i].totalScore) {
                User temp = users[i];
                users[i] = users[j];
                users[j] = temp;
            }
        }
    }

    
    printf("\n=========== LEADERBOARD SCORE!!!!! ===========\n");
    printf("Rank  Username        Score   Games\n");
    printf("----------------------------------\n");

    for(int i = 0; i < count && i < 5; i++) {
        printf("%-5d %-15s %-7d %-5d\n",
               i + 1,
               users[i].username,
               users[i].totalScore,
               users[i].totalGames);
    }

    printf("================END==================\n");
}