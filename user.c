#include <stdio.h>
#include <string.h>
#include "user.h"

void saveUser(User u) {
    FILE *fp = fopen("users.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if(temp == NULL) {
        printf("Error creating temp file\n");
        return;
    }

    char name[50];
    int games, score;
    int found = 0;

    if(fp != NULL) {
        while(fscanf(fp, "%s %d %d", name, &games, &score) != EOF) {
            if(strcmp(name, u.username) == 0) {
                fprintf(temp, "%s %d %d\n", u.username, u.totalGames, u.totalScore);
                found = 1;
            } else {
                fprintf(temp, "%s %d %d\n", name, games, score);
            }
        }
        fclose(fp);   
    }

   if(found == 0) {
        fprintf(temp, "%s %d %d\n", u.username, u.totalGames, u.totalScore);
    }

    fclose(temp);   

    
    if(remove("users.txt") != 0) {
        printf("Warning: users.txt not removed or didn't exist\n");
    }

   
    if(rename("temp.txt", "users.txt") != 0) {
        printf("Error renaming file\n");
    } else {
        printf("User data saved successfully!\n");
    }
}

User login(char username[]) {
    FILE *fp = fopen("users.txt", "r");

    User u;
    int found = 0;

    if(fp != NULL) {
        while(fscanf(fp, "%s %d %d", u.username, &u.totalGames, &u.totalScore) != EOF) {
            if(strcmp(u.username, username) == 0) {
                found = 1;
                break;
            }
        }
        fclose(fp);
    }

    if(found) {
        printf("Welcome back %s!\n", username);
        printf("Previous Score: %d | Games: %d\n", u.totalScore, u.totalGames);
    } else {
        printf("New user created!\n");
        strcpy(u.username, username);
        u.totalGames = 0;
        u.totalScore = 0;
    }

    return u;
}