#ifndef USER_H
#define USER_H

typedef struct {
    char username[50];
    int totalGames;
    int totalScore;
} User;


User login(char username[]);
void saveUser(User u);

#endif