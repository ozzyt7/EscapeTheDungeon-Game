#include <stdio.h>
#include <string.h>
#include "monster.h"
#include "../player/player.h"
#include "../upgrade/upgrade.h"


Monster firstM, secondM, thirdM, fourthM, fifthM, sixthM;
Monster *m1 = &firstM, *m2 = &secondM, *m3 = &thirdM, *m4 = &fourthM, *m5 = &fifthM, *m6 = &sixthM;

void initializeMonsters(void){
    firstM.hp = 60;
    firstM.dmg = 10;
    firstM.monsterNum = 1;
    firstM.shieldIncrOnDeath = 30;
    firstM.isSkipTurn = 0;
    firstM.hasStaggerMeter = 0;
    firstM.isStaggeredForRound = 0;
    firstM.hasLifeSteal = 0;
    firstM.lifeStealMultiplier = 0.0;

    secondM.hp = 120;
    secondM.dmg = 10;
    secondM.monsterNum = 2;
    secondM.shieldIncrOnDeath = 50;
    secondM.isSkipTurn = 0;
    secondM.hasStaggerMeter = 0;
    secondM.isStaggeredForRound = 0;
    secondM.hasLifeSteal = 0;
    secondM.lifeStealMultiplier = 0.0;

    thirdM.hp = 200;
    thirdM.dmg = 10;
    thirdM.monsterNum = 3;
    thirdM.shieldIncrOnDeath = 100;
    thirdM.isSkipTurn = 0;
    thirdM.hasStaggerMeter = 0;
    thirdM.isStaggeredForRound = 0;
    thirdM.hasLifeSteal = 0;
    thirdM.lifeStealMultiplier = 0.0;

    fourthM.hp = 260;
    fourthM.dmg = 20;
    fourthM.monsterNum = 4;
    fourthM.shieldIncrOnDeath = 150;
    fourthM.isSkipTurn = 0;
    fourthM.hasStaggerMeter = 0;
    fourthM.isStaggeredForRound = 0;
    fourthM.hasLifeSteal = 0;
    fourthM.lifeStealMultiplier = 0.0;

    fifthM.hp = 300;
    fifthM.dmg = 20;
    fifthM.monsterNum = 5;
    fifthM.shieldIncrOnDeath = 180;
    fifthM.isSkipTurn = 0;
    fifthM.hasStaggerMeter = 1;
    fifthM.isStaggeredForRound = 0;
    fifthM.hasLifeSteal = 1;
    fifthM.lifeStealMultiplier = 0.2;

    sixthM.hp = 340;
    sixthM.dmg = 20;
    sixthM.monsterNum = 6;
    sixthM.shieldIncrOnDeath = 0;
    sixthM.isSkipTurn = 0;
    sixthM.hasStaggerMeter = 0;
    sixthM.isStaggeredForRound = 0;
    sixthM.hasLifeSteal = 0;
    sixthM.lifeStealMultiplier = 0.0;
}


char m1NameTag[20] = "ESTREED THE ANGULAR";
char m1Name[20] = "Estreed The Angular";
char m1FirstMsg[60] = "UGH, THERE'S MORE OF YOU? FINE, I'LL DEAL WITH YOU QUICKLY!";
char m1DeathMsg[59] = "WAIT, I'M DYING! WHAT, I WAS BESTED?! NO, THIS CAN'T BE!!!";

char m2NameTag[18] = "REGIS THE TWISTED";
char m2Name[18] = "Regis The Twisted"; 
char m2FirstMsg[52] = "HAHA!! WHAT PUNY HUMAN THINKS HE CAN CHALLENGE ME?!"; 
char m2DeathMsg[44] = "IMPOSSIBLE!! HOW COULD THIS HAPPEN TO ME!!!";
char m2UsrDthMsg[68] = "FOOLISH MORTAL! I PITY YOUR SIMPLE-MINDEDNESS!! I DIDN'T EVEN TRY!!";

char m3NameTag[22] = "GROOOB THE INSATIABLE";
char m3Name[22] = "Grooob The Insatiable"; 
char m3FirstMsg[63] = "OOOOHH HEHEEEE!! HOW DELICIOUS, MORE FLESH FOR ME TO CONSUME!!"; 
char m3DeathMsg[50] = "NOOOOOO!! MY FOOD!! YOU WOULD'VE BEEN SO TASTY!!!";
char m3UsrDthMsg[69] = "MINE! MINE! YOU'RE ALL MINEEEEEEE!! I WILL SAVOUR THIS TENDER MEAT!!";

char m4NameTag[20] = "GILTSPUR THE MIGHTY"; 
char m4Name[20] = "Giltspur The Mighty";
char m4FirstMsg[114] = "A-HUMPH! HOW DARE A MERE HUMAN TRY TO MEASURE UP TO THE LIKES OF ME! YOU AREN'T WORTHY OF BEING IN MY PRESENCE!";
char m4DeathMsg[108] = "OUTRAGEOUS!!! YOU WILL RUE THIS DAY EARTHLING, I SWEAR IT!! I WILL RISE AGAIN! THE MIGHTY WILL NEVER FALL!!";
char m4UsrDthMsg[84] = "KNOW YOUR PLACE MAGGOT!! JUST THE THOUGHT OF THESE FEEBLE BEINGS ASSAULTS MY BRAIN!";

char m5NameTag[22] = "IVELLY THE RELENTLESS";
char m5Name[22] = "Ivelly The Relentless";
char m5FirstMsg[79] = "MY MY! WELL I COULD USE A NEW EYEBALL SCRATCHER AND YOU'RE THE PERFECT SIZE!!!";
char m5DeathMsg[107] = "I WANNA A REMATCH! LETS GO AGAIN! BEST 2 OUT OF 3, C'MON DON'T DO THIS!! I CAN'T LOSE TO THE LIKES OF YOU!";
char m5UsrDthMsg[99] = "YAAAAH! DON'T FRET MORTAL, YOU'RE LIFE WASN'T A TOTAL WASTE! YOU'RE GONNA HIT ALL THE RIGHT SPOTS!";


char m6NameTag[22] = "BLUGGARD THE WRETCHED";
char m6Name[22] = "Bluggard The Wretched"; 
char m6FirstMsg[90] = "WHAT'S THIS, YOU SUBDUED THE OTHERS?! HOW INTERESTING, YOU CAME THIS FAR JUST TO LOSE!!";
char m6DeathMsg[106] = "RAAAAAAHHH!! INCONCEIVABLE! CURSE THOSE INSOLENT CREATURES FOR NOT STOPPING YOU, CAUSING THIS TRAVESTY!!!";
char m6UsrDthMsg[111] = "THIS WAS QUITE ENTERTAINING! YOU WERE ONE OF THE STRONGER ONES I'VE FOUGHT! STAND PROUD HUMAN YOU ARE STRONG!!";
char m6Phase2Msg[77] = "IT SEEMS I UNDERESTIMATED YOUR ABILITY!! YOU'VE FORCED ME TO PUT MY ALL IN!!";

void initializeMonsterMsg(void){
    m1->monsterMsg[0] = m1NameTag, m1->monsterMsg[1] = m1Name, m1->monsterMsg[2] = m1FirstMsg, m1->monsterMsg[3] = m1DeathMsg; //Impossible for user to die on first monster as it's a practice monster
    m2->monsterMsg[0] = m2NameTag, m2->monsterMsg[1] = m2Name, m2->monsterMsg[2] = m2FirstMsg, m2->monsterMsg[3] = m2DeathMsg, m2->monsterMsg[4] = m2UsrDthMsg;
    m3->monsterMsg[0] = m3NameTag, m3->monsterMsg[1] = m3Name, m3->monsterMsg[2] = m3FirstMsg, m3->monsterMsg[3] = m3DeathMsg, m3->monsterMsg[4] = m3UsrDthMsg;
    m4->monsterMsg[0] = m4NameTag, m4->monsterMsg[1] = m4Name, m4->monsterMsg[2] = m4FirstMsg, m4->monsterMsg[3] = m4DeathMsg, m4->monsterMsg[4] = m4UsrDthMsg;
    m5->monsterMsg[0] = m5NameTag, m5->monsterMsg[1] = m5Name, m5->monsterMsg[2] = m5FirstMsg, m5->monsterMsg[3] = m5DeathMsg, m5->monsterMsg[4] = m5UsrDthMsg;
    m6->monsterMsg[0] = m6NameTag, m6->monsterMsg[1] = m6Name, m6->monsterMsg[2] = m6FirstMsg, m6->monsterMsg[3] = m6DeathMsg, m6->monsterMsg[4] = m6UsrDthMsg, m6->monsterMsg[5] = m6Phase2Msg;

}

void MonsterDmgFunction(int inputAtkEnchantment, Player *ptrPlayer, Monster *ptrMonster, Upgrade *ptrUpg){
    if (inputAtkEnchantment == 'f' || inputAtkEnchantment == 'F'){
        freezeAtkFunction(ptrMonster, ptrUpg);
    }

    if (inputAtkEnchantment == 'b' || inputAtkEnchantment == 'B'){
        blanketAtkFunction(ptrMonster, ptrUpg);
    }

    if (ptrMonster->isSkipTurn){
        if (ptrMonster->isSkipTurn == -1){
            ptrMonster->isSkipTurn = 0;
        }
        else{
            (ptrMonster->isSkipTurn)--;
            if (ptrMonster->isSkipTurn == 0){
                ptrMonster->isSkipTurn = -1;
            }
            return;
        }
    }

    if (ptrPlayer->shield > 0){
        ptrPlayer->shield -= ptrMonster->dmg;
        if (ptrPlayer->shield < 0){
            ptrPlayer->hp += ptrPlayer->shield;
            ptrPlayer->shield = 0;
        }
    }
   else{
       ptrPlayer->hp -= ptrMonster->dmg;
    }
    
    printf("\n\nThe monster does %d damage points to you!\n", ptrMonster->dmg);
    if (ptrMonster->hasLifeSteal){
        monsterLifeStealFunction(ptrMonster, ptrMonster->dmg);
    }
    printf("\n");
    return;
}


int checkForStagger(Player *playerPtr, Monster *monsterPtr){
    if (!monsterPtr->isStaggeredForRound){
        playerPtr->staggerDmg += playerPtr->dmgDealtOnTurn;
    }

    if (playerPtr->staggerDmg >= 60){
        monsterPtr->isStaggeredForRound = 1;
        playerPtr->staggerMeterMax = playerPtr->staggerDmg;
        return 1;
    }
    return 0;
}

int staggerFunction(Monster *monsterPtr, Player *playerPtr){
    if (monsterPtr->isStaggeredForRound == 4){
        monsterPtr->isStaggeredForRound = 0;
        playerPtr->staggerDmg = 0;
        printf("\nThe stagger period has ended\n");
        return 0;

    }
    (monsterPtr->isStaggeredForRound)++;
    printf("\nThe monster is staggered! Inflict as much damage as possible!!\n");
    return 1;
}


void displayName(int monsterNum, char *name){
    switch(monsterNum){
        case 3:
            printf("\n\t\t\t");
            break;
        case 4:
            printf("\n\t\t\t\t  ");
            break;
        case 5:
            printf("\n\t\t\t\t ");
            break;
        default:
            printf("\n\t\t  ");
            break;
    }
    printf("*=*=");
    for (int x = 0; x < strlen(name); x+=2){
        printf("*=");
    }
    printf("*=*\n");
    switch(monsterNum){
        case 3:
            printf("\t\t\t");
            break;
        case 4:
            printf("\t\t\t\t  ");
            break;
        case 5:
            printf("\t\t\t\t ");
            break;
        default:
            printf("\t\t  ");
            break;
    }
    printf("|   %s   |\n", name);
    switch(monsterNum){
        case 3:
            printf("\t\t\t");
            break;
        case 4:
            printf("\t\t\t\t  ");
            break;
        case 5:
            printf("\t\t\t\t ");
            break;
        default:
            printf("\t\t  ");
            break;
    }
    printf("*=*=");
    for (int x = 0; x < strlen(name); x+=2){
        printf("*=");
    }
    printf("*=*\n");
    return;
}

void displayHpBar(int maxHp, int mNum, Monster *mPtr){
    int hpDisplay;
    if (mNum == 1){
        hpDisplay = mPtr->hp / 2;  
    }
    else {
        hpDisplay = mPtr->hp / 4;
    }
    if (mPtr->hp >= 100){
        printf("\n                 -");
    }
    else{
        printf("\n               -");
    }
    for (int r = 0; r < maxHp + 1; r++){
        printf("-");
    }
    printf("\nVillain Hp: %d", mPtr->hp);
	if (mPtr->hp >= 100){
        printf("  |");
    }
    else if (mPtr->hp < 100 && mPtr->hp >= 10){       
        printf(" |");
    }
	else{
        printf("  |");
	}

    for (int j = 0; j < hpDisplay; j++){
        printf("#");
    }
    if (hpDisplay < maxHp){
        for (int k = hpDisplay; k < maxHp; k++){
            printf(" ");
        }
    }
    if (mPtr->hp >= 100){
        printf("|\n                 -");
    }
    else{  
        printf("|\n               -");
    }
    for (int t = 0; t < maxHp + 1; t++){
        printf("-");
    }
    printf("\n\n");
}

void displayMsg(int monsterNum, char *msg){
    switch (monsterNum){
        case 2:
            if (strlen(msg) > 65){
                printf(" ");
                break;
            }
            printf("    ");
            break;
        case 3:
            if (strlen(msg) > 65){
                printf("   ");
                break;
            }
            if (strlen(msg) < 60){
                printf("\t    ");
                break;
            }
            printf("\t");  
            break;
        case 5:
            if (strlen(msg) > 100){
                printf("   ");
                break;
            }
            if (strlen(msg) < 80){
                printf("\t   ");
                break;
            }
            printf("\t");
            break;
        default:
            if (strlen(msg) < 100 && strlen(msg) > 80){
                printf("\t");
                break;
            }
            printf("  ");
            break;
    }
    for (int i = 0; i < strlen(msg); i++){
        printf("-");
    }
    printf("--------\n");
    switch (monsterNum){
        case 2:
            if (strlen(msg) > 65){
                printf(" ");
                break;
            }
            printf("    ");
            break;
        case 3:
            if (strlen(msg) > 65){
                printf("   ");
                break;
            }
            if (strlen(msg) < 60){
                printf("\t    ");
                break;
            }
            printf("\t");  
            break;
        case 4:
            if (strlen(msg) < 100){
                printf("\t");
                break;
            }
            printf("  ");
            break;
        case 5:
            if (strlen(msg) > 100){
                printf("   ");
                break;
            }
            if (strlen(msg) < 80){
                printf("\t   ");
                break;
            }
            printf("\t");
            break;
        default:
            if (strlen(msg) < 100 && strlen(msg) > 80){
                printf("\t");
                break;
            }
            printf("  ");
            break;
    }

    printf("|   %s   |\n", msg);

    switch (monsterNum){
        case 2:
            if (strlen(msg) > 65){
                printf(" ");
                break;
            }
            printf("    ");
            break;
        case 3:
            if (strlen(msg) > 65){
                printf("   ");
                break;
            }
            if (strlen(msg) < 60){
                printf("\t    ");
                break;
            }
            printf("\t");  
            break;
        case 4:
            if (strlen(msg) < 100){
                printf("\t");
                break;
            }
            printf("  ");
            break;
        case 5:
            if (strlen(msg) > 100){
                printf("   ");
                break;
            }
            if (strlen(msg) < 80){
                printf("\t   ");
                break;
            }
            printf("\t");
            break;
        default:
            if (strlen(msg) < 100 && strlen(msg) > 80){
                printf("\t");
                break;
            }
            printf("  ");
            break;
    }
    for (int i = 0; i < strlen(msg); i++){
        printf("-");
    }
    printf("--------\n");
}

void displayStaggerMeter(Player *playerPtr, Monster *monsterPtr){
    printf("Stagger Meter:   ");
    int staggerDisplay;

    if (monsterPtr->isStaggeredForRound == 4){
        playerPtr->staggerMeterMax = 0;
        staggerDisplay = playerPtr->staggerMeterMax;
    }
    else if (monsterPtr->isStaggeredForRound){
        if (monsterPtr->isStaggeredForRound == 1){
            staggerDisplay = playerPtr->staggerMeterMax;
        }
        else{
            playerPtr->staggerMeterMax /= 2;
            staggerDisplay = playerPtr->staggerMeterMax;
        }
    }
    else{
        staggerDisplay = playerPtr->staggerDmg;
    }

    for (int i = 0; i < staggerDisplay; i += 2){
        printf("--");
    }
    printf("\n\n");
}
