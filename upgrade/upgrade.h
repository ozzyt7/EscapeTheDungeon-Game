#ifndef UPGRADE_H
#define UPGRADE_H

typedef struct Player Player;
typedef struct Monster Monster;

#define UPGNAME1 "Saw-Scaled Venomous Enrichment"    //poison ability
#define UPGNAME2 "Wings of Ursus"                    //increase shield amount
#define UPGNAME3 "Convex's Ocular Fragment"          //increase chance of hp packet
#define UPGNAME4 "Macrotis Velox's Enchanment"       //sneak attack to bypass battle
#define UPGNAME5 "Atelerix's Amalgamation"           //increase pw damage
#define UPGNAME6 "Elixir of Dyggo"                   //extra life
#define UPGNAME7 "Acheron's Staff of Reaving Bedlam" //player gets brought back to life and has to kill monster in next attack to proceed (last stand)
#define UPGNAME8 "Istrian's Blanket"                 //monster does no damage for 1 turn (blanket atk)
#define UPGNAME9 "Arms of Avaritia's Army"           //gain pw
#define UPGNAME10 "Ashes of Cappensis"               //reduce monster starting health
#define UPGNAME11 "Psora Device"                     //player sacrifices 1 turn doing no damage but significant damage is dealt to monster in 2 turns (explosive atk)
#define UPGNAME12 "Luach's Balloon"                  //significant damage is dealt to monster but there is a chance of damage also being dealt to player
#define UPGNAME13 "Khione's Promise"                 //After 3 turns, monster does no damage for 2 turns (freeze atk)
#define UPGNAME14 "Ranka's Spyglass"                 //player replays the previous turn
#define UPGNAME15 "Aminen Furari's Tongue"           //life steal ability for all attacks
#define UPGNAME16 "Heart of Satyrs"                  //reduce hp sacrificed in enhanced attack
#define UPGNAME17 "Ornatus Imuri's Enhancement"      //increase damage of enhanced attack
#define UPGNAME18 "Dorsatum's Spine"                 //does damage to monster at beginning of battle
#define UPGNAME19 "Weald of Diazi"                   //does additional damage each attack
#define UPGNAME20 "Book of Fanteeg"                  //does damage over 2 turns (portal atk)
#define UPGNAME21 "Brew of Enlil's Burden"           //increased damage on all attacks for 3 turns
#define UPGNAME22 "Yvimtor's Bell"                   //increase chance of critical hit

#define UPGDESCRIPTION1 \
"Coat your attacks in a poison derived from the elusive underdweller Echis, dealing an additional 5 damage points " \
"to all monsters after each attack!\n"

#define UPGDESCRIPTION2 \
"Belonging to the goddess Patrona, she bestows her blessings only on winners. Wear these wings to gain her favour and honour her in battle." \
"\nUnder the aegis of Patrona and upon victory after each battle, she grants an additional 30 shield points!\n"

#define UPGDESCRIPTION3 \
"Stolen from the carcass of the giant Convex The Panoptic, who fell in the Great Battle of Strenua, use a shard from his eye " \
"to increase your chance of finding a health packet by 10%!\n"

#define UPGDESCRIPTION4 \
"Twin trickster gods, Sleip and Sylix, love horseplay and tormenting unsuspecting individuals with their antics.\nThey see your " \
"plight and wish to aid in your predicament, or so it seems. They offer a potion that will turn you invisible\nand allow you to sneak " \
"past the monster and bypass the next battle. However, the potion has a 60% chance of failing midway through,\nwhich will reveal your plan " \
"to the monster, enraging it and causing the monster to start battle with 20% more health!\n"

#define UPGDESCRIPTION5 \
"Iractus attempted to squirm his way out of a deal made with celestial deities and witnessed his homeworld get destroyed in return. As the sole " \
"survivor and cursed to wander the cosmos in solitude for eons,\ntake this potion infused with all his hatred and agony and increase the " \
"damage of power attacks by 20%!\n"

#define UPGDESCRIPTION6 \
"The benevolent Silvanus, king of the realm Sobek, detests hardship of any kind. Imprisoned by his 13 sons, who all later perished due to " \
"infighting, for they all vied for his title.\nUpon returning, Silvanus held no hate in his heart and simply wished to feel the wind kiss his " \
"face and see flowers bloom. He takes pity on your suffering and hopes to ease your pain.\nReceive this elixir from his prized treasury and be " \
"given a new life upon death!\n"

#define UPGDESCRIPTION7 \
"Meikai, ruler of the underworld, loves a gamble and craves a rich variety of souls. She has an abundance of human souls but few monster souls. " \
"Use this staff to summon her and strike a bargain.\nIf you die, Meikai will postpone your trip to the afterlife and grant you the state of Last " \
"Stand. With 1 health point, you will get 1 final chance to slay the monster.\nIf successful, Meikai will swap your souls, and the monster will " \
"take your place. You will be replenished with full health, and Meikai will drag the monster down to her domain!\nFail to finish off the creature, " \
"and be damned to the greuling depths of Meikai's making to suffer for all eternity!\n"

#define UPGDESCRIPTION8 \
"The Istrians, a magical race from the planet Olm. Every day the sun would awake at sunrise and lie its head to rest at sunset.\nOne night during " \
"its slumber, the Istrians snuck up and covered the sun in their bewitched blanket. This entrapped the sun in perpetual dormancy, and it never " \
"rose again,\nengulfing the entire world in darkness forever. Enchant your attack with this blanket, triggering the monster to sleep for one turn " \
"where it will do no damage to you!\n(To use this ability, add the letter b to your attack, ex: 1b or 1B)\n"

#define UPGDESCRIPTION9 \
"Ridiculed from birth for being born weakest in his clan, Avaritia trained and longed for power. He ascended to its leader, but his greed for " \
"control never diminished.\nHe ceaselessly expands his dominion solely using force and extends his arms to those who share his lust for power. " \
"Embrace his arms and gain an additional power attack,\nthough he'll eventually come for what's yours!\n"

#define UPGDESCRIPTION10 \
"Keere, a primordial being, birthed her child Cappensis. Isolated for the majority of her existence, Keere felt joy raising her daughter. However, " \
"Cappensis was abducted and later killed,\nwith her corpse being discovered on the outer reaches of the realm Cornix. Upon viewing her daughter's " \
"body, Keere's screams echoed across the universe as she vowed vengeance upon the assailants.\nCharring the body, as her pain was unbearable, she " \
"scours the universe to this day searching for the cutthroats. Cover yourself with the cursed ashes, which harm all monsters, reducing their starting" \
"\nhealth by 8%!\n"

#define UPGDESCRIPTION11 \
"Little is known of the disgraced outlaw Hallog Latro. Wanted in every realm, he gained notoriety by performing brazen heists on high-profile " \
"individuals whose wealth stretched across dimensions.\nHis run-and-gun methodology, coupled with his elaborate theatrics during heists, became " \
"a spectacle for witnesses to behold while simultaneously thwarting the most sophisticated and complex security systems\ngalaxies had to offer. " \
"Tales of his infamous escapades spread throughout, reaching the far edges of the realms, and while copycats have sprung up, very few have managed " \
"to live up to his reputation.\nStill on the run, you never know where Hallog will strike next. Use this undetonated explosive device recovered from " \
"the scene of one of his crimes.\nAttach it onto monsters where you do no damage for 1 turn, but after 2 turns the device will explode, unleashing " \
"60 damage points!\n"

#define UPGDESCRIPTION12 \
"The twisted Bocan was a prolific serial killer who terrorized the people of the planet Posy. Targeted for their lifespans being mysteriously longer " \
"than any of the known species, Bocan was enthralled\nby the prospect of achieving immortality and desired to harness their life to unlock its secrets. " \
"He harvested the souls of children as his macabre and cruel mind viewed their remaining life as ripe for the taking, slaughtering dozens of them over " \
"decades. He ultimately failed in his pursuits, as he was captured and later set aflame as punishment for his deeds. Remnants of his body were reduced " \
"to the dust he\ntried so hard to avoid. Use this object, which is imbued with the vengeful spirits of his victims, and unleash them upon the next monster, " \
"dealing 80 damage points. However, due to their unrelenting rage,\nit is difficult for them to recognize friend from foe. So, there is a 50% chance the " \
"children also attack you, causing 40 damage points!\n"

#define UPGDESCRIPTION13 \
"Khione is a sentient planet that drifts throughout the Cizin dimension. This barren world was covered in subzero weather, as its core is largely comprised " \
"of ice. Wanderers soon stumbled upon this desolate\nwasteland and began to settle and call it their home. Khione overzealously welcomed the travellers, " \
"but as arctic temperatures aren't ideal for sustaining life, the inhabitants began to create technologies\nthat caused the planet's surface to get warmer. " \
"Khione, outraged by the settlers' actions and disheartened by their unwavering ignorance, vowed to relinquish all ties with every life form. In her ire," \
"\nshe conjured biting winds and polar storms that plummeted the planet's temperature to unrecorded depths, resulting in no life prospering on her shores ever " \
"again. Enchant your attack with her promise, which\ncauses the monster to slowly freeze for 3 turns and then solidify for 2 turns, dealing no damage to you!" \
"\n(To use this ability, add the letter f to your attack. ex: 1f or 1F)\n"

#define UPGDESCRIPTION14 \
"Zurvan was a timid disciple of the god Aevum and enjoyed stargazing. One time when he was young, the stars came alive, and he watched in awe as the constellations " \
"connected and became moving pictures.\nThe stars had the ability to read Zurvan's mind as anything he thought of; the stars would reenact. It was not long before " \
"Zurvan began including himself in these demonstrations. He would see himself\novercoming the insurmountable, achieving the greatest of feats and reaping all " \
"the rewards life had to offer. Then the stars stopped moving, and Zurvan realized he had spent decades wasting away observing\nthe stars. He was now old and " \
"decaying, and with his short remaining life, he pleaded to Aevum for more time. Aevum, amused by his predicament, offered him an enchanted spyglass with the " \
"ability to\nrewind time. Zurvan hastily accepted without fully hearing Aevum's proposition. The item had yet to be enchanted, and Zurvan had unknowingly trapped " \
"his soul as his spirit would power the object, and\nhe would bear witness to the time-bending adventures of others forever. Use this cursed spyglass to look back " \
"and redo the last turn when fighting a monster!\n"

#define UPGDESCRIPTION15 \
"The Mellori realm is the grounds where the Libitir feast. A cursed species populated by creatures who seek out those who aren't quite alive nor fully " \
"dead. Their candidates are the ones who roam haphazardly,\nbeing unable to identify themselves amongst the living, or those who have died horrific deaths, and their " \
"souls remain trapped in the mortal plane. The Libitir prey on these individuals, with their carnal\ninstincts having the ability to pick up their scent planets " \
"away. Once they find their target, they savagely drain their life force, leaving the victim shriveled and rotten. Ingest the flesh of a Libitir\nto gain its power " \
"and obtain 20% life steal on all attacks dealt to monsters!\n"
 
#define UPGDESCRIPTION16 \
"Hundreds of blocks of ice circulate throughout the Thoth galaxy. When light hits these chunks, it diffracts into bundles of beams. When enough of these diffractions " \
"occur, light interferes, creating\nmassive collections of narrow light at differing wavelengths, giving birth to what locals dub a light forest, due to the upright " \
"beams resembling trees. They are classfied as environments having their own\necosystem made up of countless light-based species. The Satyrs, gigantic furry animals " \
"resides in one of these forests called Nutalli. They have been hunted over centuries for their healing and\npreservation properties, teetering on extinction with " \
"only one remaining in Nutalli. Use the heart of Satyrs to reduce the health lost when using Enhanced Attack by 20%!\n"

#define UPGDESCRIPTION17 \
"The planet Coffeyi is overrun with malevolent monsters that wreak havoc and seek to cause a cataclysmic event that will end the world. A young boy, Anno and his " \
"friend Melu, who's a bear, fight off\nthese creatures, hoping to rid the world of this vermin and restore peace to their people. They became fast friends, sharing " \
"the same goal, and made a promise to always fight the monsters together. One day\nMelu was badly injured and died in battle. Anno in his grief and not losing sight " \
"of their objective hollowed out Melu's body and fitted him with cybernetic components, increasing Melu's strength and speed\ntenfold. Anno climbs into Melu's " \
"enhanced body, and using their combined might, Anno pilots Melu when fighting in battle, keeping their promise and continuing on their quest to save their world. " \
"Use this\nbionic enhancment to increase the damage of Enhanced Attack by 30%!\n" 

#define UPGDESCRIPTION18 \
"Attack with the spine of a creature and drain 100 health points from a monster!\n"

#define UPGDESCRIPTION19 \
"Unlock this pet who deals 8 damage points to monster after every attack!\n"

#define UPGDESCRIPTION20 \
"Use this book and open a portal to a meteor shower dealing 35 damage points to a monster for 2 turns!\n"

#define UPGDESCRIPTION21 \
"Chug this brew during battle and deal 50% more damage on all attacks for the next 3 turns!\n"

#define UPGDESCRIPTION22 \
"Ring the bell and increase the chance of getting a critical hit by 10%!\n"

typedef struct Upgrade{
    int poison;
    int extraHpBonus;
    int shieldBuff;
    int blanketAtk;
    int newLife;
    int lastStand;
    int isLastStandSuccess;
    int isSneakAtk;
    int ashesAtk;
    int explosiveAtk;
    int explosiveTimer;
    int explosiveTimerEnd;
    int isBalloonAtk;
    int freezeAtk;
    int freezeTimer;
    int freezeTimerEnd;
    int rewindAbility;
    int isRewindActive;
    int usableItemsActive;
    int isLifeStealActive;
    double lifeStealMultiplier;
    int numPets;
    int potionAtk;
    int potionTimer;
    int potionTimerEnd;
    double potionAtkMultiplier;
    int playerAtkVal;
    int portal;
    int portalTimer;
    int portalTimerEnd;
    int spineAtk;
    int critChanceIncr;
    int *usableItems[4]; //index 0 = explosive atk, index 1 = rewind atk, index 2 = portal atk, index 3 = potion atk
    char *usableItemsNames[4]; //names match index of upgrades in usableItems arr
    int *itemTimers[4]; //index 0 = explosive timer, index 1 = feeze atk timer, index 2 = portal atk timer, index 3 = potion timer
} Upgrade;

typedef struct SnapshotGame{
    int playerHpOriginalVal;
    int playerShieldOriginalVal;
    int monsterHpOriginalVal;
    int playerHpDifference;
    int playerShieldDifference;
    int monsterHpDifference;
    int playerAtk;
    int atkAttachment;
    int isUsableItemExpiredLastTurn;
    int usableItemIndex;
} SnapshotGame;

extern Upgrade upgradeList, *upgPtr;
extern SnapshotGame gameState;

void initializeUpgradeList(void);
void initializeUsableItems(void);
void initializeUsableItemsNames(void);
void initializeUsableItemsTimers(void);
void upgradeAdd(Player*, Upgrade*, int);
void ashesDecayFunction(Monster*, Upgrade*);
void balloonAtkFunction(Player*, Monster*, Upgrade*);
void blanketAtkFunction(Monster*, Upgrade*);
void explosiveFunction(Monster*, Upgrade*);
void extraLife(Player*, Upgrade*);
void freezeAtkFunction(Monster*, Upgrade*);
void lastStandFunction(Player*, Upgrade*);
void lastStandSuccessFunction(Player*, Upgrade*);
void monsterLifeStealFunction(Monster*, int);
void petFunction(Monster*, Upgrade*);
void playerLifeStealFunction(Player*, Upgrade*, int);
void poisonFunction(Monster*, Upgrade*);
void portalFunction(Monster *, Upgrade*);
int potionAtkEffect(Upgrade*, int);
void potionFunction(Player*, Upgrade*);
void spineAtkFunction(Monster*, Upgrade*);
void rewindFunction(int*, int, Player*, Monster*, Upgrade*);
int sneakAtkFunction(Player*, Monster*, Upgrade*, char *, char *, int, int);
void takeSnapshotHp(Player*, Monster*, int);
void takeSnapshotAtk(int);
void takeSnapshotAtkAttachment(int);
void decrTotalUsableItems(Upgrade*);
void incrTotalUsableItems(Upgrade*);

#endif
