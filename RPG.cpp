#include "RealRPG.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// DungeonBoard Implementation

DungeonBoard::DungeonBoard(int _size) : MaxLoot(_size / 2), MaxMonster(_size), size(_size) {
    srand(static_cast<unsigned int>(time(0)));
    
    // Allocate board state
    boardState = new char*[size];
    for (int i = 0; i < size; i++) {
        boardState[i] = new char[size];
        for (int j = 0; j < size; j++) {
            if (i == 0 || i == size - 1) {
                boardState[i][j] = '-';
            } 
            else if (j == 0 || j == size - 1) {
                boardState[i][j] = '|';
            }
            else {
                boardState[i][j] = ' ';
            }
        }
    }
    
    SetEntrance();
    SetLoot();
    SetMonsters();
}

void DungeonBoard::SetEntrance() {
    int wall = rand() % 4;
    int position = rand() % (size - 2) + 1;
    
    switch (wall) {
        case 0: // Left wall
            xin = position;
            yin = 0;
            boardState[position][0] = 'X';
            break;
        case 1: // Top wall
            xin = 0;
            yin = position;
            boardState[0][position] = 'X';
            break;
        case 2: // Right wall
            xin = position;
            yin = size - 1;
            boardState[position][size - 1] = 'X';
            break;
        case 3: // Bottom wall
            xin = size - 1;
            yin = position;
            boardState[size - 1][position] = 'X';
            break;
    }
}

void DungeonBoard::SetLoot() {
    NumLoot = rand() % MaxLoot + 1;
    Loot = new int*[NumLoot];
    
    for (int i = 0; i < NumLoot; i++) {
        int row, column;
        int attempts = 0;
        
        // Find empty spot for loot
        do {
            row = rand() % (size - 2) + 1;
            column = rand() % (size - 2) + 1;
            attempts++;
        } while (boardState[row][column] != ' ' && attempts < 100);
        
        if (attempts < 100) {
            boardState[row][column] = 'T';
            Loot[i] = new int[2];
            Loot[i][0] = row;
            Loot[i][1] = column;
        } else {
            // If no spot found, reduce loot count
            Loot[i] = new int[2];
            Loot[i][0] = -1;
            Loot[i][1] = -1;
        }
    }
}

void DungeonBoard::SetMonsters() {
    NumMonster = rand() % MaxMonster + 1;
    Monsters = new int*[NumMonster];
    
    for (int i = 0; i < NumMonster; i++) {
        int row, column;
        int attempts = 0;
        
        // Find empty spot for monster
        do {
            row = rand() % (size - 2) + 1;
            column = rand() % (size - 2) + 1;
            attempts++;
        } while (boardState[row][column] != ' ' && attempts < 100);
        
        if (attempts < 100) {
            boardState[row][column] = 'M';
            Monsters[i] = new int[2];
            Monsters[i][0] = row;
            Monsters[i][1] = column;
        } else {
            // If no spot found, store invalid position
            Monsters[i] = new int[2];
            Monsters[i][0] = -1;
            Monsters[i][1] = -1;
        }
    }
}

DungeonBoard::~DungeonBoard() {
    // Clean up board state
    for (int i = 0; i < size; i++) {
        delete[] boardState[i];
    }
    delete[] boardState;

    // Clean up monsters
    for (int i = 0; i < NumMonster; i++) {
        delete[] Monsters[i];
    }
    delete[] Monsters;

    // Clean up loot
    for (int i = 0; i < NumLoot; i++) {
        delete[] Loot[i];
    }
    delete[] Loot;
}

ostream& operator<<(ostream& os, const DungeonBoard& db) {
    for (int i = 0; i < db.size; i++) {
        for (int j = 0; j < db.size; j++) {
            os << db.boardState[i][j] << "  ";
        }
        os << endl;
    }
    return os;
}

// Character Implementation

Character::Character() {
    HP = 80 + rand() % 21;  // 80-100 HP
    ATK = 5 + rand() % 6;   // 5-10 ATK
}

int Character::GetHP() const {
    return HP;
}

int Character::GetATK() const {
    return ATK;
}

bool Character::isAlive() const {
    return HP > 0;
}

void Character::TakeDamage(int damage) {
    HP -= damage;
    if (HP < 0) {
        HP = 0;
    }
}

// Party Implementation

Party::Party() {
    size = 2;
    Team = new Character[size];
    Loot = rand() % 10 + 1;
}

Party::~Party() {
    delete[] Team;
}

void Party::AddUnit() {
    if (!CanAddUnit()) {
        return;
    }
    
    // Create new larger array
    Character* newTeam = new Character[size + 1];
    
    // Copy existing characters
    for (int i = 0; i < size; i++) {
        newTeam[i] = Team[i];
    }
    
    // Delete old array
    delete[] Team;
    
    // Update team pointer and size
    Team = newTeam;
    size++;
}

void Party::RemoveUnit(int index) {
    if (index < 0 || index >= size || size <= 1) {
        return;
    }
    
    // Create new smaller array
    Character* newTeam = new Character[size - 1];
    
    // Copy characters before index
    for (int i = 0; i < index; i++) {
        newTeam[i] = Team[i];
    }
    
    // Copy characters after index
    for (int i = index + 1; i < size; i++) {
        newTeam[i - 1] = Team[i];
    }
    
    // Delete old array
    delete[] Team;
    
    // Update team pointer and size
    Team = newTeam;
    size--;
}

void Party::AddLoot() {
    Loot += rand() % 10 + 1;
}

Character* Party::GetTeam() {
    return Team;
}

const Character* Party::GetTeam() const {
    return Team;
}

int Party::GetSize() const {
    return size;
}

int Party::GetLoot() const {
    return Loot;
}

bool Party::CanAddUnit() const {
    return size < 5;
}

void Party::RemoveDeadUnits() {
    for (int i = size - 1; i >= 0; i--) {
        if (!Team[i].isAlive()) {
            RemoveUnit(i);
        }
    }
}

// Monster Implementation

Monster::Monster() {
    HP = 20 + rand() % 21;  // 20-40 HP
    ATK = 1 + rand() % 6;   // 1-6 ATK
}

int Monster::GetHP() const {
    return HP;
}

int Monster::GetATK() const {
    return ATK;
}

bool Monster::isAlive() const {
    return HP > 0;
}

void Monster::TakeDamage(int damage) {
    HP -= damage;
    if (HP < 0) {
        HP = 0;
    }
}

// MonsterParty Implementation

MonsterParty::MonsterParty() {
    size = 1 + rand() % 5;  // 1-5 monsters
    Team = new Monster[size];
}

MonsterParty::~MonsterParty() {
    delete[] Team;
}

void MonsterParty::AddMob() {
    if (!CanAddMob()) {
        return;
    }
    
    // Create new larger array
    Monster* newTeam = new Monster[size + 1];
    
    // Copy existing monsters
    for (int i = 0; i < size; i++) {
        newTeam[i] = Team[i];
    }
    
    // Delete old array
    delete[] Team;
    
    // Update team pointer and size
    Team = newTeam;
    size++;
}

void MonsterParty::RemoveMob(int index) {
    if (index < 0 || index >= size || size <= 1) {
        return;
    }
    
    // Create new smaller array
    Monster* newTeam = new Monster[size - 1];
    
    // Copy monsters before index
    for (int i = 0; i < index; i++) {
        newTeam[i] = Team[i];
    }
    
    // Copy monsters after index
    for (int i = index + 1; i < size; i++) {
        newTeam[i - 1] = Team[i];
    }
    
    // Delete old array
    delete[] Team;
    
    // Update team pointer and size
    Team = newTeam;
    size--;
}

int MonsterParty::GetSize() const {
    return size;
}

Monster* MonsterParty::GetTeam() {
    return Team;
}

const Monster* MonsterParty::GetTeam() const {
    return Team;
}

bool MonsterParty::CanAddMob() const {
    return size < 5;
}

void MonsterParty::RemoveDeadMobs() {
    for (int i = size - 1; i >= 0; i--) {
        if (!Team[i].isAlive()) {
            RemoveMob(i);
        }
    }
}

void MonsterParty::AttackParty(Party& p) {
    if (size == 0 || p.GetSize() == 0) {
        return;
    }
    
    // Random monster attacks random character
    int monsterIndex = rand() % size;
    int targetIndex = rand() % p.GetSize();
    
    int damage = Team[monsterIndex].GetATK();
    p.GetTeam()[targetIndex].TakeDamage(damage);
    
    // Random character counter-attacks
    if (p.GetTeam()[targetIndex].isAlive()) {
        int counterDamage = p.GetTeam()[targetIndex].GetATK();
        Team[monsterIndex].TakeDamage(counterDamage);
    }
}
