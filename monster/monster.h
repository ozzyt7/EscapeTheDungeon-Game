#ifndef MONSTER_H
#define MONSTER_H

typedef struct Player Player;
typedef struct Upgrade Upgrade;

typedef struct Monster{
    int hp;
    int dmg;
    int monsterNum;
    int shieldIncrOnDeath;
    int isSkipTurn;
    int hasStaggerMeter;
    int isStaggeredForRound;
    int hasLifeSteal;
    double lifeStealMultiplier;
    char *monsterMsg[6];  //index 0 = NameTag display, index 1 = Name regular, index 2 = First msg, index 3 = Death msg, index 4 = Death msg on usr death, index 5 = Second phase msg
} Monster;

extern Monster firstM, secondM, thirdM, fourthM, fifthM, sixthM;
extern Monster *m1, *m2, *m3, *m4, *m5, *m6;

void initializeMonsters(void);
void initializeMonsterMsg(void);
void MonsterDmgFunction(int, Player*, Monster*, Upgrade*);
int checkForStagger(Player*, Monster*);
int staggerFunction(Monster*, Player*);
void displayName(int, char *);
void displayHpBar(int, int, Monster*);
void displayMsg(int, char *);
void displayStaggerMeter(Player*, Monster*);


#endif


