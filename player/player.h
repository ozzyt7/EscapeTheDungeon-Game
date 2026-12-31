#ifndef PLAYER_H
#define PLAYER_H

typedef struct Monster Monster;
typedef struct Upgrade Upgrade;

typedef struct Player{
    int hp;
    int shield;
    int atkDmg;
    int pw;
    int pwDmg;
    int eDmg;
    int eHpTaken;
    int critCount;
    int staggerDmg;
    int staggerMeterMax;
    int monsterHpTracker;
    int dmgDealtOnTurn;
} Player;

extern Player player;
extern Player* playerPtr;


void initializePlayer(void);
int atkFunction(int, int, int, Player*, Monster*, Upgrade*);
int critChance(Player*, Upgrade*);

#endif
