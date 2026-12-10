#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <math.h>
#include <cstdio>

enum classes
{
    warrior = 1, mage, rogue, paladin
};


int Character_menu() {
    int choice;
    printf("chose your character\n"
        "1. Warrior\n"
        "2. Mage\n"
        "3. Rogue\n"
        "4. Paladin\n");
    scanf("%d", &choice);
    printf("\n");
    return choice;
}

int Combat_menu(bool turn) {
    turn ? printf("Player 1 ")
        : printf("Player 2 ");

    printf("chose your action\n"
        "1. Attack (1d10 + mod)\n"
        "2. Heal (2d8)(-2 mana)\n"
        "3. Skill\n");

    int choice;
    scanf("%d", &choice);
    return choice;
}

int Warrior_skill_menu() {
    int choice = 0;
    do
    {
        printf("1. Pommel strike (stun) - 2 mana\n"
            "2. Power slash - 3 mana\n"
            "0. Back\n");

        int choice = 0;
        scanf("%d", &choice);
    } while (choice != 1 || choice != 2 || choice != 0 );
    system("cls");
    return choice;
}

int Mage_skill_menu() {
    printf("1. Ray of frost - 2 mana\n"
        "2. Fire ball - 5 mana\n"
        "0. Back\n");

    int choice = 0;
    scanf("%d", &choice);
    system("cls");
    return choice;
}

int Rogue_skill_menu() {
    printf("1. Backstab - 2 mana\n"
        "2. demon rush - 3 mana\n"
        "0. Back\n");

    int choice = 0;
    scanf("%d", &choice);
    system("cls");
    return choice;
}

int Paladin_skill_menu() {
    printf("1. Healing prayer - 3 mana\n"
        "2. Divine smite - 3 mana\n"
        "0. Back\n");

    int choice = 0;
    scanf("%d", &choice);
    system("cls");
    return choice;
}


int main()
{
    int maxHpP1 = 0, lifeP1 = 0,
        attackP1 = 0, armorP1 = 0, dodgeP1 = 0,
        ClassP1,
        manaP1 = 0, maxManaP1 = 5, manaRegenP1 = 1,
        statusP1 = 0;

    int maxHpP2 = 0, lifeP2 = 0,
        attackP2 = 0, armorP2 = 0, dodgeP2 = 0,
        ClassP2,
        manaP2 = 0, maxManaP2 = 5, manaRegenP2 = 1,
        statusP2 = 0;

    /////////////////////////
    //Statuses///////////////
    //0: no status///////////
    //1: Stun, skip turn/////
    //2: regen, 1d8 heal/////
    /////////////////////////

    printf("Player 1 ");
    ClassP1 = Character_menu();

    switch (ClassP1) {
    case 1:
        maxHpP1 = 100;
        lifeP1 = 100;
        attackP1 = 4;
        armorP1 = 1;
        dodgeP1 = 0;
        break;

    case 2:
        maxHpP1 = 75;
        lifeP1 = 75;
        attackP1 = 4;
        armorP1 = 0;
        dodgeP1 = 5;
        manaP1 = 2;
        maxManaP1 = 10;
        manaRegenP1 = 2;
        break;

    case 3:
        maxHpP1 = 60;
        lifeP1 = 60;
        attackP1 = 8;
        armorP1 = 0;
        dodgeP1 = 15;
        break;

    case 4:
        maxHpP1 = 125;
        lifeP1 = 125;
        attackP1 = 2;
        armorP1 = 3;
        dodgeP1 = 0;
        manaP1 = 3;
        manaRegenP1 = 2;
        break;
    }

    system("cls");

    printf("Player 2 ");
    ClassP2 = Character_menu();

    switch (ClassP2) {
    case 1:
        maxHpP2 = 100;
        lifeP2 = 100;
        attackP2 = 4;
        armorP2 = 1;
        dodgeP2 = 0;
        break;

    case 2:
        maxHpP2 = 75;
        lifeP2 = 75;
        attackP2 = 6;
        armorP2 = 0;
        dodgeP2 = 5;
        manaP2 = 2;
        maxManaP2 = 10;
        manaRegenP2 = 2;
        break;

    case 3:
        maxHpP2 = 60;
        lifeP2 = 60;
        attackP2 = 8;
        armorP2 = 0;
        dodgeP2 = 15;
        break;

    case 4:
        maxHpP2 = 125;
        lifeP2 = 125;
        attackP2 = 2;
        armorP2 = 3;
        dodgeP2 = 0;
        manaP2 = 3;
        manaRegenP2 = 2;
        break;
    }

    system("cls");

    // P1 = true, P2 = false
    bool turn = true;
    bool hit = true;
    bool skipped = false;
    int action, damage, heal;

    while (lifeP1 > 0 && lifeP2 > 0) {
        skipped = false;

        printf("\nSummary:\n"
            "P1:\n   life = %d\n   mana = %d\n"
            "P2:\n   life = %d\n   mana = %d\n\n",
            lifeP1, manaP1, lifeP2, manaP2);

        action = Combat_menu(turn);
        system("cls");

        if (turn) {
            manaP1 += manaRegenP1;

            if (statusP1 == 1)
                action = 0;

            if (statusP1 == 2) {
                heal = (rand() % 8 + 1);
                lifeP1 += heal;
                printf("P1 healed for %d damage", heal);
            }

            switch (action) {
            case 0:
                statusP1 = 0;
                printf("*Stunned* turn skipped");
                break;

            case 1:
                if ((rand() % 100) > dodgeP2 + 20) {
                    damage = (rand() % 10 + 1) + attackP1 - armorP2;
                    lifeP2 -= damage;
                    printf("P1 hit P2 for %d damage\n", damage);
                }
                else {
                    printf("P2 dodged the attack\n");
                }
                break;

            case 2:
                if (manaP1 >= 2) {
                    manaP1 -= 2;
                    heal = (rand() % 8 + 1) + (rand() % 8 + 1);
                    lifeP1 += heal;

                    printf("P1 healed for %d damage\n", heal);

                    if (lifeP1 > maxHpP1)
                        lifeP1 = maxHpP1;
                }
                else {
                    printf("Insufficient mana");
                }
                break;

            case 3:
            {
                int skillChoice = 0;

                switch (ClassP1) {
                case 1:
                    skillChoice = Warrior_skill_menu();

                    switch (skillChoice) {
                    case 1:
                        if (manaP1 >= 2) {
                            manaP1 -= 2;

                            if ((rand() % 100) > dodgeP2 + 30) {
                                damage = (rand() % 8 + 1) + attackP1 - armorP2;
                                lifeP2 -= damage;
                                statusP2 = 1;
                                printf("P1 hit P2 for %d damage\n", damage);
                            }
                            else {
                                printf("P2 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 2:
                        if (manaP1 >= 3) {
                            manaP1 -= 3;

                            if ((rand() % 100) > dodgeP2 * 2 + 25) {
                                damage = (rand() % 10 + 1)
                                    + (rand() % 10 + 1)
                                    + attackP1 - armorP2;

                                lifeP2 -= damage;
                                printf("P1 hit P2 for %d damage\n", damage);
                            }
                            else {
                                printf("P2 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 0:
                        skipped = true;
                        break;
                    }
                    break;

                case 2:
                    skillChoice = Mage_skill_menu();

                    switch (skillChoice) {
                    case 1:
                        if (manaP1 >= 2) {
                            manaP1 -= 2;

                            if ((rand() % 100) > dodgeP2 / 2 + 15) {
                                damage = (rand() % 10 + 3)
                                    + attackP1 - armorP2;

                                lifeP2 -= damage;
                                printf("P1 hit P2 for %d damage\n", damage);
                            }
                            else {
                                printf("P2 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 2:
                        if (manaP1 >= 5) {
                            manaP1 -= 5;

                            if ((rand() % 100) > dodgeP2 + 15) {
                                damage = (rand() % 10 + 1)
                                    + (rand() % 10 + 1)
                                    + attackP1 * 2 - armorP2;

                                lifeP2 -= damage;
                                printf("P1 hit P2 for %d damage\n", damage);
                            }
                            else {
                                printf("P2 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 0:
                        skipped = true;
                        break;
                    }
                    break;

                case 3:
                    skillChoice = Rogue_skill_menu();

                    switch (skillChoice) {
                    case 1:
                        if (manaP1 >= 2) {
                            manaP1 -= 2;

                            if ((rand() % 100) > dodgeP2 + 15) {
                                damage = (rand() % 12 + 1)
                                    + attackP1 * 3 - armorP2 / 2;

                                lifeP2 -= damage;
                                printf("P1 hit P2 for %d damage\n", damage);
                            }
                            else {
                                printf("P2 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 2:
                        if (manaP1 >= 3) {
                            manaP1 -= 3;

                            if ((rand() % 100) > dodgeP2 + 15) {
                                damage = (rand() % 8 + 1)
                                    + (rand() % 8 + 1)
                                    + (rand() % 8 + 1)
                                    + attackP1 * 2 - armorP2;

                                lifeP2 -= damage;
                                printf("P1 hit P2 for %d damage\n", damage);
                            }
                            else {
                                printf("P2 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 0:
                        skipped = true;
                        break;
                    }
                    break;

                case 4:
                    skillChoice = Paladin_skill_menu();

                    switch (skillChoice) {
                    case 1:
                        if (manaP1 >= 3) {
                            manaP1 -= 3;
                            heal = (rand() % 10 + 1) + (rand() % 8 + 1);
                            lifeP1 += heal;
                            statusP1 = 2;

                            printf("P1 healed for %d damage\n", heal);

                            if (lifeP1 > maxHpP1)
                                lifeP1 = maxHpP1;
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 2:
                        if (manaP1 >= 3) {
                            manaP1 -= 3;

                            if ((rand() % 100) > dodgeP2 + 25) {
                                damage = (rand() % 10 + 1)
                                    + (rand() % 10 + 1)
                                    + (rand() % 10 + 1)
                                    - armorP2;

                                lifeP2 -= damage;
                                printf("P1 hit P2 for %d damage\n", damage);
                            }
                            else {
                                printf("P2 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 0:
                        skipped = true;
                        break;
                    }
                    break;
                }

                break;
            }

            default:
                printf("input not recognised, restarting turn...");
                skipped = true;
                break;
            }

            if (skipped)
                manaP1 -= manaRegenP1;
        }
        else {
            manaP2 += manaRegenP2;

            if (statusP2 == 1)
                action = 0;

            if (statusP1 == 2) {
                heal = (rand() % 8 + 1);
                lifeP1 += heal;
                printf("P1 healed for %d damage", heal);
            }

            switch (action) {
            case 0:
                statusP2 = 0;
                printf("*Stunned* turn skipped");
                break;

            case 1:
                if ((rand() % 100) > dodgeP1 + 20) {
                    damage = (rand() % 10 + 1) + attackP2 - armorP1;
                    lifeP1 -= damage;
                    printf("P2 hit P1 for %d damage\n", damage);
                }
                else {
                    printf("P1 dodged the attack\n");
                }
                break;

            case 2:
                if (manaP2 >= 2) {
                    manaP2 -= 2;
                    heal = (rand() % 8 + 1) + (rand() % 8 + 1);
                    lifeP2 += heal;

                    printf("P2 healed for %d damage\n", heal);

                    if (lifeP2 > maxHpP2)
                        lifeP2 = maxHpP2;
                }
                else {
                    printf("Insufficient mana");
                }
                break;

            case 3:
            {
                int skillChoice = 0;

                switch (ClassP2) {
                case 1:
                    skillChoice = Warrior_skill_menu();

                    switch (skillChoice) {
                    case 1:
                        if (manaP2 >= 2) {
                            manaP2 -= 2;

                            if ((rand() % 100) > dodgeP1 + 30) {
                                damage = (rand() % 8 + 1) + attackP2 - armorP1;
                                lifeP1 -= damage;
                                statusP1 = 1;
                                printf("P2 hit P1 for %d damage\n", damage);
                            }
                            else {
                                printf("P1 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 2:
                        if (manaP2 >= 3) {
                            manaP2 -= 3;

                            if ((rand() % 100) > dodgeP1 * 2 + 25) {
                                damage = (rand() % 10 + 1)
                                    + (rand() % 10 + 1)
                                    + attackP2 - armorP1;

                                lifeP1 -= damage;
                                printf("P2 hit P1 for %d damage\n", damage);
                            }
                            else {
                                printf("P1 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 0:
                        skipped = true;
                        break;
                    }
                    break;

                case 2:
                    skillChoice = Mage_skill_menu();

                    switch (skillChoice) {
                    case 1:
                        if (manaP2 >= 2) {
                            manaP2 -= 2;

                            if ((rand() % 100) > dodgeP1 / 2 + 15) {
                                damage = (rand() % 10 + 3)
                                    + attackP2 - armorP1;

                                lifeP1 -= damage;
                                printf("P2 hit P1 for %d damage\n", damage);
                            }
                            else {
                                printf("P1 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 2:
                        if (manaP2 >= 5) {
                            manaP2 -= 5;

                            if ((rand() % 100) > dodgeP1 + 15) {
                                damage = (rand() % 10 + 1)
                                    + (rand() % 10 + 1)
                                    + attackP2 * 2 - armorP1;

                                lifeP1 -= damage;
                                printf("P2 hit P1 for %d damage\n", damage);
                            }
                            else {
                                printf("P1 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 0:
                        skipped = true;
                        break;
                    }
                    break;

                case 3:
                    skillChoice = Rogue_skill_menu();

                    switch (skillChoice) {
                    case 1:
                        if (manaP2 >= 2) {
                            manaP2 -= 2;

                            if ((rand() % 100) > dodgeP1 + 15) {
                                damage = (rand() % 12 + 1)
                                    + attackP2 * 3 - armorP1 / 2;

                                lifeP1 -= damage;
                                printf("P2 hit P1 for %d damage\n", damage);
                            }
                            else {
                                printf("P1 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 2:
                        if (manaP2 >= 3) {
                            manaP2 -= 3;

                            if ((rand() % 100) > dodgeP1 + 15) {
                                damage = (rand() % 8 + 1)
                                    + (rand() % 8 + 1)
                                    + (rand() % 8 + 1)
                                    + attackP2 * 2 - armorP1;

                                lifeP2 -= damage;
                                printf("P2 hit P1 for %d damage\n", damage);
                            }
                            else {
                                printf("P1 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 0:
                        skipped = true;
                        break;
                    }
                    break;

                case 4:
                    skillChoice = Paladin_skill_menu();

                    switch (skillChoice) {
                    case 1:
                        if (manaP2 >= 3) {
                            manaP2 -= 3;
                            heal = (rand() % 10 + 1) + (rand() % 8 + 1);
                            lifeP2 += heal;
                            statusP2 = 2;

                            printf("P2 healed for %d damage\n", heal);

                            if (lifeP2 > maxHpP2)
                                lifeP2 = maxHpP2;
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 2:
                        if (manaP2 >= 3) {
                            manaP2 -= 3;

                            if ((rand() % 100) > dodgeP1 + 25) {
                                damage = (rand() % 10 + 1)
                                    + (rand() % 10 + 1)
                                    + (rand() % 10 + 1)
                                    - armorP1;

                                lifeP1 -= damage;
                                printf("P2 hit P1 for %d damage\n", damage);
                            }
                            else {
                                printf("P1 dodged the attack\n");
                            }
                        }
                        else {
                            skipped = true;
                        }
                        break;

                    case 0:
                        skipped = true;
                        break;
                    }
                    break;
                }

                break;
            }

            default:
                printf("input not recognised, restarting turn...");
                skipped = true;
                break;
            }

            if (skipped)
                manaP2 -= manaRegenP2;
        }

        if (!skipped)
            turn = !turn;
    }

    if (lifeP1 > lifeP2)
        printf("P1 won!\n");

    if (lifeP2 > lifeP1)
        printf("P2 won!\n");

    return 0;
}