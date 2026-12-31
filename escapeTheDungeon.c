#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include "images/images.h"
#include "player/player.h"
#include "monster/monster.h"
#include "upgrade/upgrade.h"

void preGame(void);
int battleFunction(Player*, Monster*, Upgrade*);
int playAgain(void);
int getInput(char *, int, Upgrade*);
void extraHp(Player*, Upgrade*, int);
int upgradeCheckpoint(Upgrade*);


//returning 0 means player exits game, returning 1 means wants to restart game, returning 2 means player advances to next stage
int main(){
    preGame();
    int cap = 10;
    char *name = (char *)malloc(cap);
    if (!name){
        printf("\nError: Memory allocation failed.\n\n");
        return 0;
    }

    while (1){
        int len = 0;
        printf("Enter your username: ");
        while (fgets(name + len, cap - len, stdin)){
            len += strlen(name + len);
            if (len > 0 && name[len - 1] == '\n') {
                name[len - 1] = '\0';
			    len--; 
                break;
            } 
            if (len >= cap - 1){
                cap *= 2;
                char *tmp = (char *)realloc(name, cap);
                if (!tmp) {
                    printf("\nError: Realloc failed.\n\n");
                    free(name);
                    return 0;
                }
                name = tmp;
            }
        }

    if (feof(stdin)){
        free(name);
	    printf("\n\nEOF encountered.\n\n");
	    return 0;
    }
    int isNotValid = 0;
    for (int i = 0; i < len; i++){
        if (isspace((unsigned char)name[i]) && name[i] != '\n'){
	        isNotValid++;
            break;
		}
    }
    if (isNotValid || len == 0){
	    printf("Invalid input. Please don't include spaces.\n\n");
        continue;
    }
    break;
    }
    printf("\n\nGood Luck on your journey %s!\n\n", name);
    srand(time(NULL));
    sleep(1);

    while (1){
        Monster *monsterPtrs[6] ={m1, m2, m3, m4, m5, m6};
        int upgSelected, lenMonsterArr = sizeof(monsterPtrs) / sizeof(Monster*), exitGame = 0, startOver = 0, extraHpAmnt = 30;
        initializePlayer();
        initializeMonsters();
        initializeMonsterMsg();
        initializeUpgradeList();
        initializeUsableItems();
        initializeUsableItemsNames();
        initializeUsableItemsTimers();
        
        //Start game
        for (int i = 0; i < lenMonsterArr; i++){
            int phaseResult = battleFunction(playerPtr, *(monsterPtrs + i), upgPtr);

            if (!phaseResult){
                exitGame = 1;
                break;
            }

            if (phaseResult == 1){
                startOver = 1;
                break;
            }

            if (i % 2){
                extraHpAmnt += 10;
            }

            extraHp(playerPtr, upgPtr, extraHpAmnt);
            upgSelected = upgradeCheckpoint(upgPtr);

            if (!upgSelected){
                exitGame = 1;
                break;
            }

            upgradeAdd(playerPtr, upgPtr, upgSelected);
            sleep(3);
        }

        if (startOver){
            continue;
        }

        if (exitGame){
            break;
        }

        endDisplay(); 
	    char endMsg[52] = "YOU FIND A DOORWAY LEADING TO THE EXIT AND ESCAPE!!";
        printf("\n\t*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*\n\t|   %s   |\n\t*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*\n\n", endMsg);
	    printf("Congratulations %s!!!\nYou defeated all the monsters!! You discover a passage with a flight of stairs! You ascend the staircase and escape the dungeon! Well done!", name);
        break;
    }
    free(name);
    printf("\n\nThank you for playing!!\n\n");
    return 0;
}

void preGame(){
    printf("\n\n\t\t*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*\n\t\t|   Welcome To The Cursed Dungeon!!   |\n\t\t*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*\n");
    printf("\nMonsters lurk these halls and devour whoever they encounter.\nYou are trapped and must defeat all the monsters to escape.\nAre you able to step up to the challenge and conquer the dungeon?\n");
    printf("Or will you, like many others before you, fall victim to these treacherous creatures.\nThat outcome rests in your hands!\n");
    printf("\n\t\t\t  How To Play:\nThere are 6 monsters in the dungeon: 5 regular monsters and 1 boss monster.\nEnter 1 for basic attacks, 2 for power attacks and 3 for enhanced attacks. Basic attacks do 10 damage points and power attacks do 30 damage points.\n");
    printf("During each basic attack, there is a 10%% chance it becomes a critical hit, in which case the attack does double damage points.\nIf you get more than one critical hit in a single playthrough, your basic attack increases by 10 damage points for each critical hit.\n");
    printf("Enhanced attack allows you to deal 50 damage points, but you lose 30 total health including shield points.\nThe monsters deal between 10 to 30 damage points. You gain shield points for defeating monsters.\n");
    printf("Between each battle there is a 10%% chance you stumble upon a health pack and gain extra health points.\nAlso, between battles you reach checkpoints where you can unlock upgrades, which are made up of magical items littered within the dungeon.");
    printf("\nUpgrades have the chance of showing up at multiple checkpoints. If the same upgrade is chosen at different checkpoints, the effects stack and can continue to stack infinitely.\n\n\n");
}


int battleFunction(Player *ptrPlayer, Monster *monsterPtr, Upgrade *ptrUpg){
    int firstMsgDisplay = 1, secondPhaseDisplay = 1, secondPhaseTrigger = 0, lenArrItems = sizeof(ptrUpg->usableItems) / sizeof(int *), lenArrTimers = sizeof(ptrUpg->itemTimers) / sizeof(int *), isFirstRoundPrevRound = 2;
    int atkOutcome, maxHp, atkDmgIncr, pwDmgIncr, eDmgIncr;
    char inputArr[4];
    
    if (monsterPtr->monsterNum == 1){
        maxHp = monsterPtr->hp / 2;
    }
    else{
        maxHp = monsterPtr->hp / 4;
    }
    switch(monsterPtr->monsterNum){
        case 1:
            printf("\nThe First Monster Approaches\n");
            break;
        case 2:
            printf("\nThe Second Monster Approaches\n");
            break;
        case 3:
            printf("\nThe Third Monster Approaches\n");
            break;
        case 4:
            printf("\nThe Fourth Monster Approaches\n");
            break;
        case 5:
            printf("The Fifth Monster Approaches\n");
            sleep(1);
            printf("\nThis creature has a stagger meter and 20%% life steal. Build the meter by inflicting damage. Once the meter is full, all non-upgrade attacks do 50%% more damage for 3 turns.\n");
            sleep(2);
            break;
        default:
            printf("\nThe Final Monster Approaches\n"); 
            break;
    }
    sleep(1);
    
    if (ptrUpg->isSneakAtk){
        if (sneakAtkFunction(ptrPlayer, monsterPtr, ptrUpg, monsterPtr->monsterMsg[0], monsterPtr->monsterMsg[3], monsterPtr->monsterNum, maxHp)){
            sleep(2);
            return 2;
        }
        if (monsterPtr->monsterNum == 1){
            maxHp = monsterPtr->hp / 2;
        }
        else{
            maxHp = monsterPtr->hp / 4;
        }
        sleep(2);
    }
    if (ptrUpg->isBalloonAtk){
        balloonAtkFunction(ptrPlayer, monsterPtr, ptrUpg);
        sleep(2);
    }
    if (ptrUpg->ashesAtk){
        ashesDecayFunction(monsterPtr, ptrUpg);
        sleep(2);
    }
    if (ptrUpg->spineAtk){
        spineAtkFunction(monsterPtr, ptrUpg);
        sleep(2);
    }
    
    while (1){
        displayName(monsterPtr->monsterNum, monsterPtr->monsterMsg[0]);
	    displayHpBar(maxHp, monsterPtr->monsterNum, monsterPtr);
        if (monsterPtr->hasStaggerMeter){
            displayStaggerMeter(ptrPlayer, monsterPtr);
        }

        switch(monsterPtr->monsterNum){
            case 1:
                firstMonsterDisplay();
                break;
            case 2:
                secondMonsterDisplay();
                break;
            case 3:
                thirdMonsterDisplay();
                break;
            case 4:
                fourthMonsterDisplay();
                break;
            case 5:
                fifthMonsterDisplay();
                break;
            default:
                if (monsterPtr->hp > 170){
                    sixthMonsterDisplayP1();
                }
                else{
                    sixthMonsterDisplayP2();
                    secondPhaseTrigger++;
                }
                break;
        }

        if (firstMsgDisplay){
	        displayMsg(monsterPtr->monsterNum, monsterPtr->monsterMsg[2]);
            firstMsgDisplay--;
        }
        if (secondPhaseTrigger && secondPhaseDisplay){ 
            displayMsg(monsterPtr->monsterNum, monsterPtr->monsterMsg[5]);
            monsterPtr->dmg = 30;
            printf("\n\nBluggard is ENRAGED!!! He fully comes alive and now deals %d damage points!\n\n", monsterPtr->dmg);
            secondPhaseDisplay--;
        }
        if (ptrPlayer->hp <= 0){
		    if (ptrUpg->lastStand){
		        lastStandFunction(ptrPlayer, ptrUpg);
                sleep(2);
		        continue;
		    }
		    if (ptrUpg->newLife){
                extraLife(ptrPlayer, ptrUpg);
                sleep(2);
                continue;
		    }
	        displayMsg(monsterPtr->monsterNum, monsterPtr->monsterMsg[4]);
            break;
        }

        if (ptrUpg->rewindAbility){
            takeSnapshotHp(ptrPlayer, monsterPtr, 1);
        }

        if (monsterPtr->hasStaggerMeter || ptrUpg->isLifeStealActive){
            ptrPlayer->monsterHpTracker = monsterPtr->hp;
        }

        if (monsterPtr->isStaggeredForRound){
            if (!staggerFunction(monsterPtr, ptrPlayer)){
                ptrPlayer->atkDmg -= atkDmgIncr;
                ptrPlayer->pwDmg -= pwDmgIncr;
                ptrPlayer->eDmg -= eDmgIncr;
            }
        }
        if (ptrUpg->potionTimer){
            potionFunction(ptrPlayer, ptrUpg);
            sleep(1);
        }
        

        printf("\nHealth: %d \t Shield: %d \t Power Attacks: %d\n", ptrPlayer->hp, ptrPlayer->shield, ptrPlayer->pw);
        printf("[1] Basic Attack \t [2] Power Attack \t [3] Enhanced Attack");
        if (ptrUpg->usableItemsActive){
            printf("\n\nAbilities: ");
            int upgUsableDisplay = 0;
            for (int i = 0; i < lenArrItems; i++){
                if (**(ptrUpg->usableItems + i)){
                    printf("[%d] %s\t", upgUsableDisplay + 4, *(ptrUpg->usableItemsNames + i));
                    upgUsableDisplay++;
                    if (upgUsableDisplay == ptrUpg->usableItemsActive){
                        break;
                    }
                }
            }
        }
        printf("\n\nChoose your attack: ");
        int input = getInput(inputArr, sizeof(inputArr), ptrUpg);
        if (input == -1){
            return 0;
        }
        if (!input){
            sleep(2);
            continue;
        }

        atkOutcome = atkFunction(inputArr[0] - '0', lenArrItems, isFirstRoundPrevRound, ptrPlayer, monsterPtr, ptrUpg);
        if (!atkOutcome || ptrUpg->potionTimer == 1){
            sleep(2);
            continue;
        }

        if (atkOutcome == -2){
            if (inputArr[1] != '\n'){
                printf("\nUnable to use attack enchantments such as %s or %s with %s!\n\n", UPGNAME8, UPGNAME13, UPGNAME14);
                sleep(2);
                continue;
            }
            rewindFunction(&firstMsgDisplay, isFirstRoundPrevRound, ptrPlayer, monsterPtr, ptrUpg);
            sleep(2);
            continue;
        }
        if (ptrUpg->rewindAbility && gameState.isUsableItemExpiredLastTurn){
            gameState.isUsableItemExpiredLastTurn = 0;
            gameState.usableItemIndex = 0;
        }
        if (ptrUpg->numPets){
            petFunction(monsterPtr, ptrUpg);
            sleep(1);
        }
        if (ptrUpg->portalTimer){
            portalFunction(monsterPtr, ptrUpg);
            sleep(1);
        }

        if (ptrUpg->explosiveTimer){
            explosiveFunction(monsterPtr, ptrUpg);
            sleep(1);
        }
        if (ptrUpg->freezeTimer){
            freezeAtkFunction(monsterPtr, ptrUpg);
            sleep(1);
        }

        if (ptrPlayer->monsterHpTracker){
            ptrPlayer->dmgDealtOnTurn = ptrPlayer->monsterHpTracker - monsterPtr->hp;
        }

        if (monsterPtr->hasStaggerMeter && !monsterPtr->isStaggeredForRound){
            if (checkForStagger(ptrPlayer, monsterPtr)){
                atkDmgIncr = 0.5 * ptrPlayer->atkDmg;
                pwDmgIncr = 0.5 * ptrPlayer->pwDmg;
                eDmgIncr = 0.5 * ptrPlayer->eDmg;
                ptrPlayer->atkDmg += atkDmgIncr;
                ptrPlayer->pwDmg += pwDmgIncr;
                ptrPlayer->eDmg += eDmgIncr;
            } 
        }

        if (ptrUpg->isLifeStealActive){
            playerLifeStealFunction(ptrPlayer, ptrUpg, ptrPlayer->dmgDealtOnTurn);
            sleep(1);
        }

        sleep(1);

       if (monsterPtr->hp <= 0){
            if (ptrUpg->isLastStandSuccess){
                lastStandSuccessFunction(ptrPlayer, ptrUpg);
                sleep(2);
            }
            monsterPtr->hp = 0;
            for (int j = 0; j < lenArrTimers; j++){
                if (**(ptrUpg->itemTimers + j)){
                    **ptrUpg->itemTimers = 0;
                }
            }
            if (monsterPtr->isSkipTurn){
                monsterPtr->isSkipTurn = 0;
            }
            displayName(monsterPtr->monsterNum, monsterPtr->monsterMsg[0]);
	        displayHpBar(maxHp, monsterPtr->monsterNum, monsterPtr);
            if (monsterPtr->hasStaggerMeter){
                displayStaggerMeter(ptrPlayer, monsterPtr);
                if (monsterPtr->isStaggeredForRound){
                    monsterPtr->isStaggeredForRound = 0;
                }
            }
 	        switch(monsterPtr->monsterNum){
                case 1:
                    firstMonsterDisplayDeath();
                    break;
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
                    break;
                default:
                    sixthMonsterDisplayDeathP2();
                    break;
            }
            displayMsg(monsterPtr->monsterNum, monsterPtr->monsterMsg[3]);
            if (monsterPtr->monsterNum == 6){
                printf("\nYou defeated %s!\n\n\n", monsterPtr->monsterMsg[1]);
            }
            else{
                ptrPlayer->shield += monsterPtr->shieldIncrOnDeath + ptrUpg->shieldBuff;
                printf("\nYou defeated %s! You gained %d shield points!\n\n", monsterPtr->monsterMsg[1], monsterPtr->shieldIncrOnDeath + ptrUpg->shieldBuff);
            }
	        sleep(3);
            return 2;        
        }
        
        MonsterDmgFunction(inputArr[1], ptrPlayer, monsterPtr, ptrUpg);
        if (isFirstRoundPrevRound){
            isFirstRoundPrevRound--;
        }
        if (ptrUpg->rewindAbility){
            takeSnapshotHp(ptrPlayer, monsterPtr, 0);
            takeSnapshotAtkAttachment(inputArr[1]);
        }
        sleep(1);
   }
   return playAgain();
}


int playAgain(){
    while (1){
        char usrInput[5], *usrInputPtr = usrInput;
        int r, k = 0;
        printf("\nYou died! Play Again?\n[1] Yes  [2] No\nInput: ");
        fgets(usrInput, sizeof(usrInput), stdin);
	    if (feof(stdin)){
            printf("\n\nEOF encountered.\n\n");
            return 0;
        }

        if (strchr(usrInput, '\n') == NULL){
            printf("\nInvalid input. Please enter 1 or 2, or type yes or no!\n\n");
            while ((r = getchar()) != '\n' && r != EOF);
            continue;
        }
        while (*usrInputPtr != '\0'){
            if (*usrInputPtr == ' '){
                for (unsigned long y = k; y < sizeof(usrInput) - 1; y++){
                    char tmp = *(usrInput + (y + 1));
                    *(usrInput + y) = tmp;
                }
                *(usrInput + sizeof(usrInput) - 1) =  '\0';
                continue;    
            }
            *usrInputPtr = tolower(*usrInputPtr);
            usrInputPtr++;
            k++;
        }

        if (strcmp(usrInput, "yes\n") == 0 || strcmp(usrInput, "1\n") == 0){
            return 1;
        }
        if (strcmp(usrInput, "no\n") == 0 || strcmp(usrInput, "2\n") == 0){
            break;
        }
        printf("\n\nInvalid input. Please enter 1 or 2, or type yes or no!\n\n");
        
    }
    return 0;
}

int getInput(char *input, int inputSize, Upgrade *upgPtr){
    int c;
    fgets(input, inputSize, stdin);

    if (feof(stdin)){
        printf("\n\nEOF encountered.\n\n");
        return -1;
    }
    if (strchr(input, '\n') == NULL){ //no \n means input too long for buffer so clear stdin
        while ((c = getchar()) != '\n' && c != EOF);
        printf("\nInvalid Input. Please don't include spaces and choose only the number associated with the attack or ability you wish to use! (ex: enter 1 for Basic Attack).\n\n");
        return 0;
    }
    if (input[1] != 10){
        if (input[2] != 10){
           printf("\nInvalid Input. Please don't include spaces and choose only the number associated with the attack or ability you wish to use! (ex: enter 1 for Basic Attack).\n\n");
           return 0;
        }

        if (input[1] == 'b' || input[1] == 'B'){
            if (!upgPtr->blanketAtk){
                printf("\nInvalid Input. You don't possess %s! Please don't include spaces and choose only the number associated with the attack or ability you wish to use! (ex: enter 1 for Basic Attack).\n\n", UPGNAME8);
                return 0;
            }
            else{
                return 1;
            }
        }

        if (input[1] == 'f' ||input[1] == 'F'){
            if (!upgPtr->freezeAtk){
                printf("\nInvalid Input. You don't possess %s! Please don't include spaces and choose only the number associated with the attack or ability you wish to use! (ex: enter 1 for Basic Attack).\n\n", UPGNAME13);
                return 0;
            }
            else if (upgPtr->freezeTimer){
                printf("\n%s is currently being used! Wait for the monster to break out of the ice so the spell can fully complete before using another one!\n\n", UPGNAME13);
                return 0;
            }
            else{
                return 1;
            }
        }
        printf("\nInvalid Input. Please don't include spaces and choose only the number associated with the attack or ability you wish to use! (ex: enter 1 for Basic Attack).\n\n"); 
        return 0;
    }
    return 1;
}

void extraHp(Player *ptrPlayer, Upgrade *upgPtr, int hpBonus){
    int chanceHp = (rand() % 10) + 1;
    chanceHp += upgPtr->extraHpBonus;
    if (chanceHp > 9){
        ptrPlayer->hp += hpBonus;
        printf("\nYou find a health pack. You gain %d health points\n\n", hpBonus);
        return;
    }
    return;
}


int upgradeCheckpoint(Upgrade *ptrUpg){
    int upgNumTotal = 22, option1, option2, option3;
    char upgSelect[3];

    char upg1[31] = UPGNAME1;
    char upg2[15] = UPGNAME2;   
    char upg3[25] = UPGNAME3;   
    char upg4[28] = UPGNAME4;
    char upg5[24] = UPGNAME5;
    char upg6[16] = UPGNAME6;
    char upg7[34] = UPGNAME7;
    char upg8[18] = UPGNAME8;
    char upg9[24] = UPGNAME9;
    char upg10[19] = UPGNAME10;
    char upg11[13] = UPGNAME11;
    char upg12[18] = UPGNAME12;
    char upg13[17] = UPGNAME13;
    char upg14[17] = UPGNAME14;
    char upg15[23] = UPGNAME15;
    char upg16[16] = UPGNAME16;
    char upg17[28] = UPGNAME17;
    char upg18[17] = UPGNAME18;
    char upg19[15] = UPGNAME19;
    char upg20[16] = UPGNAME20;
    char upg21[23] = UPGNAME21;
    char upg22[15] = UPGNAME22;
    
    char upgDesc1[149] = UPGDESCRIPTION1;
    char upgDesc2[246] = UPGDESCRIPTION2;
    char upgDesc3[184] = UPGDESCRIPTION3;
    char upgDesc4[486] = UPGDESCRIPTION4;
    char upgDesc5[311] = UPGDESCRIPTION5;
    char upgDesc6[448] = UPGDESCRIPTION6;
    char upgDesc7[658] = UPGDESCRIPTION7;
    char upgDesc8[542] = UPGDESCRIPTION8;
    char upgDesc9[384] = UPGDESCRIPTION9;
    char upgDesc10[598] = UPGDESCRIPTION10;
    char upgDesc11[882] = UPGDESCRIPTION11;
    char upgDesc12[956] = UPGDESCRIPTION12;
    char upgDesc13[995] = UPGDESCRIPTION13;
    char upgDesc14[1163] = UPGDESCRIPTION14;
    char upgDesc15[696] = UPGDESCRIPTION15;
    char upgDesc16[796] = UPGDESCRIPTION16;
    char upgDesc17[883] = UPGDESCRIPTION17;
    char upgDesc18[81] = UPGDESCRIPTION18;
    char upgDesc19[74] = UPGDESCRIPTION19;
    char upgDesc20[103] = UPGDESCRIPTION20;
    char upgDesc21[92] = UPGDESCRIPTION21;
    char upgDesc22[73] = UPGDESCRIPTION22;

    char *upgArr[22] = {upg1, upg2, upg3, upg4, upg5, upg6, upg7, upg8, upg9, upg10, upg11, upg12, upg13, upg14, upg15, upg16, upg17, upg18, upg19, upg20, upg21, upg22};
    char *upgArrDesc[22] = {upgDesc1, upgDesc2, upgDesc3, upgDesc4, upgDesc5, upgDesc6, upgDesc7, upgDesc8, upgDesc9, upgDesc10, upgDesc11, upgDesc12, upgDesc13, upgDesc14, upgDesc15, upgDesc16, upgDesc17, upgDesc18, upgDesc19, upgDesc20, upgDesc21, upgDesc22};

    while (1){
        option1 = rand() % upgNumTotal;
        option2 = rand() % upgNumTotal;
        option3 = rand() % upgNumTotal;

        if ((option1 == 13 || option2 == 13 || option3 == 13) && ptrUpg->rewindAbility){
            continue;
        }
        if (option1 != option2 && option2 != option3 && option1 != option3){
            break;
        }
    }

    while (1){
        printf("\n\t\tCheckpoint!! Available Upgrades:");
        printf("\n\n[1]\t\t\t%s\n\n%s\n[2]\t\t\t%s\n\n%s\n[3]\t\t\t%s\n\n%s\n[4]\t\t\tDecline All Upgrades\n\nChoose your Upgrade: ", *(upgArr + option1), *(upgArrDesc + option1), *(upgArr + option2), *(upgArrDesc + option2), *(upgArr + option3), *(upgArrDesc + option3));
        int input = getInput(upgSelect, sizeof(upgSelect), ptrUpg);
        
        if (input == -1){
            return 0;
        }
        if (!input){
            continue;
        }

        switch(upgSelect[0] - '0'){
            case 1:
                printf("\nUpgrade Added: %s\n", *(upgArr + option1));
                return option1 + 1;
            case 2:
                printf("\nUpgrade Added: %s\n", *(upgArr + option2));
                return option2 + 1;
            case 3: 
                printf("\nUpgrade Added: %s\n", *(upgArr + option3));
                return option3 + 1;
            case 4:
                return -1;
            default:
                printf("\nInvalid Input. Please only select either 1, 2, 3 or 4 and don't include spaces.\n\n");
                continue;
        }
    }
}

