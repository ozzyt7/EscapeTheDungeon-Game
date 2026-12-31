#include <stdio.h>
#include <stdlib.h>
#include "upgrade.h"
#include "../player/player.h"
#include "../monster/monster.h"
#include "../images/images.h"


SnapshotGame gameState;

Upgrade upgradeList, *upgPtr = &upgradeList;

void initializeUpgradeList(void){
    upgradeList.poison = 0;
    upgradeList.extraHpBonus = 0;
    upgradeList.shieldBuff = 0;
    upgradeList.blanketAtk = 0;
    upgradeList.newLife = 0;
    upgradeList.lastStand = 0;
    upgradeList.isLastStandSuccess = 0;
    upgradeList.isSneakAtk = 0;
    upgradeList.ashesAtk = 0;
    upgradeList.explosiveAtk = 0;
    upgradeList.explosiveTimer = 0;
    upgradeList.explosiveTimerEnd = 3;
    upgradeList.isBalloonAtk = 0;
    upgradeList.freezeAtk = 0;
    upgradeList.freezeTimer = 0;
    upgradeList.freezeTimerEnd = 4;
    upgradeList.rewindAbility = 0;
    upgradeList.isRewindActive = 0;
    upgradeList.usableItemsActive = 0;
    upgradeList.isLifeStealActive = 0;
    upgradeList.lifeStealMultiplier = 0.2;
    upgradeList.numPets = 0;
    upgradeList.potionAtk = 0;
    upgradeList.potionTimer = 0;
    upgradeList.potionAtkMultiplier = 0.6;
    upgradeList.potionTimerEnd = 4;
    upgradeList.playerAtkVal = 0;
    upgradeList.portal = 0;
    upgradeList.portalTimer = 0;
    upgradeList.portalTimerEnd = 3;
    upgradeList.spineAtk = 0;
    upgradeList.critChanceIncr = 0;
}

void initializeUsableItems(void){
    upgPtr->usableItems[0] = &upgPtr->explosiveAtk, upgPtr->usableItems[1] = &upgPtr->rewindAbility, upgPtr->usableItems[2] = &upgPtr->portal, upgPtr->usableItems[3] = &upgPtr->potionAtk; 
}

void initializeUsableItemsNames(void){
    upgPtr->usableItemsNames[0] = UPGNAME11, upgPtr->usableItemsNames[1] = UPGNAME14, upgPtr->usableItemsNames[2] = UPGNAME21, upgPtr->usableItemsNames[3] = UPGNAME20;
}


void initializeUsableItemsTimers(void){
    upgPtr->itemTimers[0] = &upgPtr->explosiveTimer, upgPtr->itemTimers[1] = &upgPtr->freezeTimer, upgPtr->itemTimers[2] = &upgPtr->portalTimer, upgPtr->itemTimers[3] = &upgPtr->potionTimer;

}

void upgradeAdd(Player *ptrPlayer, Upgrade *ptrUpg, int upgInput){
    switch (upgInput){
        case 1:
            (ptrUpg->poison)++;
            break;
        case 2:
            ptrUpg->shieldBuff += 30;
            break;
        case 3:
            (ptrUpg->extraHpBonus)++;
            break;
        case 4:
            ptrUpg->isSneakAtk = 1;
            break;
        case 5:
            ptrPlayer->pwDmg += ptrPlayer->pwDmg * 0.2;
            break;
        case 6:
            (ptrUpg->newLife)++; 
            break;
        case 7:
            (ptrUpg->lastStand)++;
            break;
        case 8:
            (ptrUpg->blanketAtk)++;
            break;
        case 9:
            (ptrPlayer->pw)++;
            break;
        case 10:
            (ptrUpg->ashesAtk)++;
            break;
        case 11:
            (ptrUpg->explosiveAtk)++;
            incrTotalUsableItems(ptrUpg);
            break;
        case 12:
            ptrUpg->isBalloonAtk = 1;
            break;
        case 13:
            (ptrUpg->freezeAtk)++;
            break;
        case 14:
            ptrUpg->rewindAbility = 1;
            incrTotalUsableItems(ptrUpg);
            break;
        case 15:
            ptrUpg->isLifeStealActive = 1;
            break;
        case 16:
            ptrPlayer->eHpTaken -= ptrPlayer->eHpTaken * 0.2;
            break;
        case 17:
            ptrPlayer->eDmg += ptrPlayer->eDmg * 0.3;
        case 18:
            (ptrUpg->spineAtk)++;
            break;
        case 19:
            (ptrUpg->numPets)++;
            petDisplay();
            printf("\nMeet your fellow companion\n\n");
            break;
        case 20:
            (ptrUpg->portal)++;
            incrTotalUsableItems(ptrUpg);
            break;
        case 21:
            (ptrUpg->potionAtk)++;
            incrTotalUsableItems(ptrUpg);
            break;
        case 22:
            ptrUpg->critChanceIncr++;
            break;
        default:
            printf("\nConfidence and Coolness buff! All upgrades Declined!!\n\n");
            break;
        }
    return;
}


void ashesDecayFunction(Monster *mPtr, Upgrade *upgPtr){
    int monsterHpDecr = mPtr->hp * (0.08 * upgPtr->ashesAtk);
    mPtr->hp -= monsterHpDecr;
    printf("\nThe curse of the ashes weakens the monster upon approach, dealing %d damage points!\n\n", monsterHpDecr);
    return;
}

void balloonAtkFunction(Player *playerPtr, Monster *monsterPtr, Upgrade *upgPtr){
    int successChance = (rand() % 10) + 1, dmgToMonster = 80, dmgToPlayer = 40;

    upgPtr->isBalloonAtk = 0;
    monsterPtr->hp -= dmgToMonster;

    if (successChance > 5){
        playerPtr->hp -= dmgToPlayer;
        printf("\nThe spirits become untethered from the balloon, wreaking havoc and dealing %d damage to the monster, while also inflicting %d damage points onto you!\n", dmgToMonster, dmgToPlayer);
        return;
    }
    printf("\nYou use the cursed balloon, and the spirits are unleashed, dealing %d damage to the monster! They turn docile afterwards and become unbounded by the object, being free to rest!\n", dmgToMonster);
    return;
}

void blanketAtkFunction(Monster *monsterPtr, Upgrade *upgPtr){
    (upgPtr->blanketAtk)--;
    monsterPtr->isSkipTurn = 1;
    printf("\nThe enchantment takes hold of the monster, making it sluggish and finally falling asleep, dealing no damage to you!\n");
    return;
}

void explosiveFunction(Monster *monsterPtr, Upgrade *upgPtr){
    if (!upgPtr->explosiveTimer){
        (upgPtr->explosiveAtk)--;
        upgPtr->explosiveTimer = 1;
        decrTotalUsableItems(upgPtr);
        printf("\nYou attach the device to the monster and the timer begins to tick down!\n");
        return;
    }

    if (upgPtr->explosiveTimer == upgPtr->explosiveTimerEnd){
        int explosionDmg = 60;
        if (upgPtr->potionTimer){
            explosionDmg += potionAtkEffect(upgPtr, explosionDmg);
        }
        monsterPtr->hp -= explosionDmg;
        gameState.isUsableItemExpiredLastTurn = 1;
        gameState.usableItemIndex = 0;
        upgPtr->explosiveTimer = 0;
        printf("\n\nThe explosive has detonated dealing %d damage points to the monster!\n\n", explosionDmg);
        return;
    }
    (upgPtr->explosiveTimer)++;
    
}

void extraLife(Player *ptrPlayer, Upgrade *ptrUpg){
    ptrPlayer->hp = 120;
    ptrPlayer->pw = 5;
    (ptrUpg->newLife)--;
    printf("\nYou consume the elixir and are granted an extra life. Make it count!\n");
    return;
}

void freezeAtkFunction(Monster *monsterPtr, Upgrade *upgPtr){
    if (!upgPtr->freezeTimer){
        (upgPtr->freezeAtk)--;
        upgPtr->freezeTimer = 1;
        printf("\nYou use the enchantment and it festers inside the monster slowly freezing it!\n");
        return;
    }

    if (upgPtr->freezeTimer == upgPtr->freezeTimerEnd){
        upgPtr->freezeTimer = 0;
        monsterPtr->isSkipTurn = 2;
        gameState.isUsableItemExpiredLastTurn = 1;
        gameState.usableItemIndex = 1;
        printf("\nThe monster is frozen solid and deals no damage to you for the next 2 turns!\n");
        return;
    }

    (upgPtr->freezeTimer)++;
    printf("\nThe monster continues to freeze!\n");

}

void lastStandFunction(Player *ptrPlayer, Upgrade *ptrUpg){
    ptrPlayer->hp = 1;
    (ptrUpg->lastStand)--;
    ptrUpg->isLastStandSuccess = 1;
    printf("\nTHIS IS LAST STAND!! You have one final attack to destroy the monster!\n");
    return;
}

void lastStandSuccessFunction(Player *ptrPlayer, Upgrade *ptrUpg){
    ptrUpg->isLastStandSuccess = 0;
    ptrPlayer->hp = 120;
    printf("\nYou escaped death and were successful in LAST STAND! You are rewarded with max health points!\n");
    return;
}

void monsterLifeStealFunction(Monster *monsterPtr, int dmg){
    int lifeStealAmnt = dmg * monsterPtr->lifeStealMultiplier;
    monsterPtr->hp += lifeStealAmnt;
    printf("\nThe monster gains %d health points from life steal!\n", lifeStealAmnt);
    return;
}

void playerLifeStealFunction(Player *playerPtr, Upgrade *upgPtr, int dmg){
    if (!dmg){
        printf("\nYou gain no health from life steal!\n");
        return;
    }

    int lifeStealAmnt = dmg * upgPtr->lifeStealMultiplier;
    playerPtr->hp += lifeStealAmnt;
    printf("\nYou gained %d health points from life steal!\n", lifeStealAmnt);
    return;
}

void petFunction(Monster *monsterPtr, Upgrade *upgPtr){
    int petDmg = 8 * upgPtr->numPets;

    if (upgPtr->potionTimer){
        petDmg += potionAtkEffect(upgPtr, petDmg);
    }

    monsterPtr->hp -= petDmg;
    printf("\nYour pet does %d damage to the monster!\n", petDmg);
    return;
}

void poisonFunction(Monster *mPtr, Upgrade *upgPtr){
    int poisonDmg = 5 * upgPtr->poison;
    mPtr->hp -= poisonDmg;

    if (upgPtr->potionTimer){
        poisonDmg += potionAtkEffect(upgPtr, poisonDmg);
    }

    printf("\nPoison flows through the monster, inflicting %d damage points!\n", poisonDmg);
    return;
}

void portalFunction(Monster *monsterPtr, Upgrade *upgPtr){
    if (upgPtr->portalTimer == upgPtr->portalTimerEnd){
        upgPtr->portalTimer = 0;
        gameState.isUsableItemExpiredLastTurn = 1;
        gameState.usableItemIndex = 2;
        return;
    }

    if (!upgPtr->portalTimer){
        upgPtr->portalTimer = 1;
        upgPtr->portal--;
        decrTotalUsableItems(upgPtr);
        return;
    }

    int dmg = 35;
    if (upgPtr->potionTimer){
        dmg += potionAtkEffect(upgPtr, dmg);
    }
    upgPtr->portalTimer++;
    monsterPtr->hp -= dmg;

    if (upgPtr->portalTimer % 2 == 0){
        printf("\nYou use the book and chant the incantation, opening a portal. Meteors rain down dealing %d damage to the monster!\n", dmg);
        return;
    }
    printf("\nThe barrage continues! Inflicting %d damage to the monster!\n", dmg);

}

int potionAtkEffect(Upgrade *ptrUpg, int dmg){
    return dmg * ptrUpg->potionAtkMultiplier;
}

void potionFunction(Player *playerPtr, Upgrade *upgPtr){
    if (upgPtr->potionTimer == upgPtr->potionTimerEnd){
        upgPtr->potionTimer = 0;
        gameState.isUsableItemExpiredLastTurn = 1;
        gameState.usableItemIndex = 3;
        playerPtr->atkDmg = upgPtr->playerAtkVal;
        playerPtr->pwDmg -= playerPtr->pwDmg * upgPtr->potionAtkMultiplier;
        playerPtr->eDmg -= playerPtr->eDmg * upgPtr->potionAtkMultiplier;
        printf("\nThe potion wears off eliminating increased damage effect on attacks!\n");
        return;
    }

    int atkDmgIncr = playerPtr->atkDmg * upgPtr->potionAtkMultiplier, pwDmgIncr = playerPtr->pwDmg * upgPtr->potionAtkMultiplier, eDmgIncr = playerPtr->eDmg * upgPtr->potionAtkMultiplier;
    if (!upgPtr->potionTimer){
        

        upgPtr->potionAtk--;
        decrTotalUsableItems(upgPtr);
        upgPtr->playerAtkVal = playerPtr->atkDmg;
        upgPtr->potionTimer = 1;

        playerPtr->atkDmg += atkDmgIncr;
        playerPtr->pwDmg += pwDmgIncr;
        playerPtr->eDmg += eDmgIncr;
        printf("\nYou consume the brew and it takes affect, increasing damage output on all attacks for the next 3 turns!\n");
        return;
    }

    upgPtr->potionTimer++;
}

void rewindFunction(int *displayFirstMsg, int prevRound, Player *ptrPlayer, Monster *ptrMonster, Upgrade *ptrUpg){
    int lenTimerArr = sizeof(ptrUpg->itemTimers) / sizeof(int *);
    ptrUpg->rewindAbility = 0;
    ptrUpg->isRewindActive = 0;
    decrTotalUsableItems(ptrUpg);
    printf("\n%d %d", gameState.isUsableItemExpiredLastTurn, gameState.usableItemIndex);

    if (prevRound == 1){
        *displayFirstMsg = 1;
    }
    for (int i = 0; i < lenTimerArr; i++){
        if (**(ptrUpg->itemTimers + i)){
            if (**(ptrUpg->itemTimers + i) == 2 && i != 1){
               **(ptrUpg->itemTimers + i) = 0;
            }
            else{
                (**(ptrUpg->itemTimers + i))--;
            }
        
        }
        printf("%d", **(ptrUpg->itemTimers + i));
    }

    if (gameState.isUsableItemExpiredLastTurn){
        switch (gameState.usableItemIndex){
            case 0:
                **(ptrUpg->itemTimers + gameState.usableItemIndex) = ptrUpg->explosiveTimerEnd; 
                break;
            case 1:
                **(ptrUpg->itemTimers + gameState.usableItemIndex) = ptrUpg->freezeTimerEnd;
                ptrMonster->isSkipTurn -= 2;
                break;
            case 2:
                **(ptrUpg->itemTimers + gameState.usableItemIndex) = ptrUpg->portalTimerEnd;
                break;
            default:
                **(ptrUpg->itemTimers + gameState.usableItemIndex) = ptrUpg->potionTimerEnd - 1;
                int atkDmgIncr = playerPtr->atkDmg * upgPtr->potionAtkMultiplier, pwDmgIncr = playerPtr->pwDmg * upgPtr->potionAtkMultiplier, eDmgIncr = playerPtr->eDmg * upgPtr->potionAtkMultiplier;
                playerPtr->atkDmg += atkDmgIncr;
                playerPtr->pwDmg += pwDmgIncr;
                playerPtr->eDmg += eDmgIncr;
                break;
        }
    }

    ptrPlayer->hp += gameState.playerHpDifference;
    ptrPlayer->shield += gameState.playerShieldDifference;
    ptrMonster->hp += gameState.monsterHpDifference;
    
    switch(gameState.playerAtk){
        case 2:
            (ptrPlayer->pw)++;
            break;
        case 4:
            (ptrUpg->explosiveAtk)++;
            incrTotalUsableItems(ptrUpg);
            break;
        case 6:
            ptrUpg->portal++;
            incrTotalUsableItems(ptrUpg);
            break;
        case 7:
            ptrUpg->potionAtk++;
            incrTotalUsableItems(ptrUpg);
            break;
        default:
            break;
    }

    if (gameState.atkAttachment == 'b' || gameState.atkAttachment == 'B'){
        (ptrUpg->blanketAtk)++;
    }
    if (gameState.atkAttachment == 'f' || gameState.atkAttachment == 'F'){
        (ptrUpg->freezeAtk)++;
    }

    if (ptrMonster->isSkipTurn == -1){
        ptrMonster->isSkipTurn = 1;
    }

    if (ptrMonster->hasStaggerMeter){
        ptrPlayer->staggerDmg -= ptrPlayer->dmgDealtOnTurn;
    }

    if (ptrMonster->isStaggeredForRound){
        if (ptrMonster->isStaggeredForRound == 2){
            ptrMonster->isStaggeredForRound = 0;
        }
        else{
            ptrMonster->isStaggeredForRound--;
        }
    }
    printf("\nYou use the spyglass and travel back in time to the previous turn!\n\n");
    return;

}

int sneakAtkFunction(Player *playerPtr, Monster *mPtr, Upgrade *upgPtr, char *monsterName, char *deathMsg, int monsterNum, int monsterHp){
    int monsterHpIncr, chanceNum = (rand() % 10) + 1;
    (upgPtr->isSneakAtk)--;

    if (chanceNum > 6){
        mPtr->hp = 0;
        displayName(monsterNum, monsterName);
        displayHpBar(monsterHp, monsterNum, mPtr);
        switch (monsterNum){
            case 2:
                secondMonsterDisplayDeath();
                break;
            case 3:
                thirdMonsterDisplayDeath();
                break;
            case 4:
                fourthMonsterDisplayDeath();
                break;
            case 5:
                fifthMonsterDisplayDeath();
            default:
                sixthMonsterDisplayDeathP1();
                break;
        }
        displayMsg(monsterNum, deathMsg);
        printf("\nYou use the potion and successfully sneak past the monster. You attack the creature from behind and defeat it in a single blow!\n\n");
        if (monsterNum != 6){
            playerPtr->shield += mPtr->shieldIncrOnDeath;
            printf("\nYou gain %d shield for defeating the monster!\n", mPtr->shieldIncrOnDeath);
        }
        return 1;
    }
    monsterHpIncr = mPtr->hp * 0.20;
    mPtr->hp += monsterHpIncr;
    printf("\nYou use the potion and start to sneak past the monster. However, the potion wears off and the monster spots your attempt at deception!\nThe creature becomes ENRAGED and starts the battle with %d more health points!\n", monsterHpIncr);
    return 0;
}

void spineAtkFunction(Monster *monsterPtr, Upgrade *upgPtr){
    int amntDecr = 100;
    (upgPtr->spineAtk)--;
    monsterPtr->hp -= amntDecr;
    printf("\nYou slash the monster with the spine depleting the monster of 100 health points!\n");
    return;

}

void takeSnapshotHp(Player *playerPtr, Monster *monsterPtr, int isStoreValues){
    if (isStoreValues){
        gameState.playerHpOriginalVal = playerPtr->hp;
        gameState.playerShieldOriginalVal = playerPtr->shield;
        gameState.monsterHpOriginalVal = monsterPtr->hp;
        return;
    }

    gameState.playerHpDifference = gameState.playerHpOriginalVal - playerPtr->hp;
    gameState.playerShieldDifference = gameState.playerShieldOriginalVal - playerPtr->shield;
    gameState.monsterHpDifference = gameState.monsterHpOriginalVal - monsterPtr->hp;
    return;
}

void takeSnapshotAtk(int userAtk){
    gameState.playerAtk = userAtk;
}

void takeSnapshotAtkAttachment(int atkEnchantment){
    gameState.atkAttachment = atkEnchantment;
}

void decrTotalUsableItems(Upgrade *ptrUpg){
    (ptrUpg->usableItemsActive)--;
}

void incrTotalUsableItems(Upgrade *ptrUpg){
    (ptrUpg->usableItemsActive)++;
}

