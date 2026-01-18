#ifndef REALRPG_H
#define REALRPG_H

#include <ostream>
using namespace std;

// DungeonBoard: Represents the game board with entrance, loot, and monsters
class DungeonBoard {
    friend ostream& operator<<(ostream& s, const DungeonBoard& db);
    
    public:
        DungeonBoard(int _size = 10);
        ~DungeonBoard();
        
        // Prevent copying to avoid double-free issues
        DungeonBoard(const DungeonBoard&) = delete;
        DungeonBoard& operator=(const DungeonBoard&) = delete;

    private:
        const int MaxLoot;
        int NumLoot;
        const int MaxMonster;
        int NumMonster;
        int size;
        
        char** boardState;
        int** Loot;
        int** Monsters;
        
        int xin;
        int yin;
        int xout;
        int yout;

        void SetEntrance();
        void SetLoot();
        void SetMonsters();
};

// Character: Represents a party member with HP and ATK
class Character {
    public:
        Character();
        bool isAlive() const;
        void TakeDamage(int damage);
        int GetATK() const;
        int GetHP() const;
        
    private:
        int HP;
        int ATK;
};

// Party: Represents the player's team of characters
class Party {
    public:
        Party();
        ~Party();
        
        void AddUnit();
        void RemoveUnit(int index);
        void AddLoot();
        void RemoveDeadUnits();
        
        int GetSize() const;
        int GetLoot() const;
        bool CanAddUnit() const;
        Character* GetTeam();
        const Character* GetTeam() const;
        
    private:
        int Loot;
        int size;
        Character* Team;
};

// Monster: Represents an enemy with HP and ATK
class Monster {
    public:
        Monster();
        int GetATK() const;
        int GetHP() const;
        bool isAlive() const;
        void TakeDamage(int damage);
        
    private:
        int HP;
        int ATK;
};

// MonsterParty: Represents a group of monsters
class MonsterParty {
    public:
        MonsterParty();
        ~MonsterParty();
        
        void AddMob();
        void RemoveMob(int index);
        void RemoveDeadMobs();
        void AttackParty(Party& p);
        
        bool CanAddMob() const;
        int GetSize() const;
        Monster* GetTeam();
        const Monster* GetTeam() const;
        
    private:
        Monster* Team;
        int size;
};

#endif // REALRPG_H
