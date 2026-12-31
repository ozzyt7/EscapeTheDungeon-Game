#include <stdio.h>
#include <stdlib.h>
#include "player.h"
#include "../monster/monster.h"
#include "../upgrade/upgrade.h"


Player user, *playerPtr = &user;

void initializePlayer(void){
    user.hp = 120;
    user.shield = 0;
    user.atkDmg = 10;
    user.pw = 5;
    user.pwDmg = 30; 
    user.eDmg = 50;
    user.eHpTaken = 30;
    user.critCount = 0;
    user.staggerDmg = 0;
    user.staggerMeterMax = 0;
    user.monsterHpTracker = 0;
    user.dmgDealtOnTurn = 0;
}

int atkFunction(int input, int lenUpgArr, int prevRound, Player *ptrPlayer, Monster *ptrMonster, Upgrade *ptrUpg){
    int upgSelectedIndex = -1;
    switch (input){
        case 1:
            if (critChance(ptrPlayer, ptrUpg)){
                ptrMonster->hp -= ptrPlayer->atkDmg * 2;
                printf("\nYou got a critical hit! You do %d damage to the enemy!\n", ptrPlayer->atkDmg * 2);
                break;
            }
            ptrMonster->hp -= ptrPlayer->atkDmg;
            printf("\nYou did %d damage to the enemy!\n", ptrPlayer->atkDmg);
            break;
        case 2:
            if (ptrPlayer->pw > 0){
                ptrMonster->hp -= ptrPlayer->pwDmg;
                (ptrPlayer->pw)--;
                printf("\nYou did %d damage to the enemy!\n", ptrPlayer->pwDmg);
                break;
            }
            else{
                printf("\nYou are out of Power Attacks!\n");
                return 0;
            }
        case 3:
            if (ptrPlayer->hp + ptrPlayer->shield <= 30){
                printf("\nUnable to perform Enhanced Attack! Health is too low!\n");
                return 0;
            }
            if (ptrPlayer->shield > 0){
                ptrPlayer->shield -= 30;
                if (ptrPlayer->shield < 0){
                    ptrPlayer->hp += ptrPlayer->shield;
                    ptrPlayer->shield = 0;
                }
            }
            else{
                ptrPlayer->hp -= ptrPlayer->eHpTaken;
            }
            ptrMonster->hp -= ptrPlayer->eDmg;
            printf("\nEnhanced Damage effect! You sacrifice %d overall health but you inflict %d damage points to the enemy!\n", ptrPlayer->eHpTaken, ptrPlayer->eDmg);
            break;
        default:
            if (input > 3){
                //match input to the index of active abilities
                upgSelectedIndex = input - lenUpgArr;
                int usableItemsCount = 0;

                for (int i = 0; i < lenUpgArr; i++){
                    if (**(ptrUpg->usableItems + i)){
                        if (usableItemsCount == upgSelectedIndex){
                            upgSelectedIndex = i;
                            break;
                        }
                        usableItemsCount++;
                        printf("%d %d\n", upgSelectedIndex, usableItemsCount);
                    }
                }
            
                switch(upgSelectedIndex){ 
                    case 0:
                        if (!ptrUpg->explosiveAtk){
                            printf("\nInvalid Input. You haven't acquired the %s yet!\n\n", UPGNAME11);
                            return 0;
                        }
                        if (ptrUpg->explosiveTimer){
                            printf("\nYou cannot attach more than one %s to the monster! Wait for the current device to detonate before attaching another one!\n\n", UPGNAME11);
                            return 0;
                        }
                        explosiveFunction(ptrMonster, ptrUpg);
                        break;
                    case 1:
                        if (!ptrUpg->rewindAbility){
                            printf("\nInvalid Input. You have not acquired %s yet!\n\n", UPGNAME14);
                            return 0;
                        }
                        if (prevRound == 2){
                            printf("\nYou cannot use %s during the first round!\n\n", UPGNAME14);
                            return 0;
                        }
                        ptrUpg->isRewindActive = 1;
                        return -2;
                    case 2:
                        if (!ptrUpg->portal){
                            printf("\nInvalid Input. You have not acquired %s yet!\n\n", UPGNAME20);
                            return 0;
                        }
                        if (ptrUpg->portalTimer){
                            printf("\nYou cannot use more than one incantation at a time! Wait for the current incantation to finish before you utter another one!\n\n");
                            return 0;
                        }
                        portalFunction(ptrMonster, ptrUpg);
                        break;
                    case 3:
                        if (!ptrUpg->potionAtk){
                            printf("\nInvalid Input. You have yet to acquire %s!\n\n", UPGNAME21);
                            return 0;
                        }
                        if (ptrUpg->potionTimer){
                            printf("\nYou are currently using %s! Wait for the effects to expire before using downing another one!\n\n", UPGNAME21);
                            return 0;
                        }
                        potionFunction(ptrPlayer, ptrUpg);
                        break;
                    default:
                        printf("\nInvalid Input. Please select the number associated with the attack or ability you wish to use!\n\n");
                        return 0;
                }
                break;
            }
            printf("\nYou can only do a Basic Attack, Power Attack or Enhanced Attack!\n");
            return 0;
    }

    if (ptrUpg->poison && ptrUpg->potionTimer != 1){
        poisonFunction(ptrMonster, ptrUpg);
    }
    
    if (ptrUpg->rewindAbility){
        if (upgSelectedIndex == -1){
            takeSnapshotAtk(input);
        }
        else{
            takeSnapshotAtk(upgSelectedIndex + 4);
        }
    }
    return 1;
}

int critChance(Player *ptrPlayer, Upgrade *ptrUpg){
    int critNum = (rand() % 10) + 1;
    critNum += 1 * ptrUpg->critChanceIncr;

    if (critNum > 9){
	    (ptrPlayer->critCount)++;
        if (ptrPlayer->critCount > 1){
	        ptrPlayer->atkDmg += 10;
	    }
        return 1;
    }
    return 0;

}