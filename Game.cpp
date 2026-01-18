#include "RealRPG.h"
#include <iostream>
using namespace std;

int main() {
    try {
        cout << "=== Dungeon RPG Game ===" << endl << endl;
        
        // Create a 10x10 dungeon board
        DungeonBoard dungeon(10);
        
        cout << "Dungeon Layout:" << endl;
        cout << "X = Entrance, M = Monster, T = Treasure" << endl << endl;
        cout << dungeon << endl;
        
        // Create a party
        Party playerParty;
        cout << "Party created with " << playerParty.GetSize() << " characters" << endl;
        cout << "Starting loot: " << playerParty.GetLoot() << endl << endl;
        
        // Display party stats
        cout << "Party Members:" << endl;
        for (int i = 0; i < playerParty.GetSize(); i++) {
            cout << "  Character " << (i + 1) << ": " 
                 << "HP=" << playerParty.GetTeam()[i].GetHP()
                 << ", ATK=" << playerParty.GetTeam()[i].GetATK() << endl;
        }
        cout << endl;
        
        // Create a monster party
        MonsterParty monsters;
        cout << "Encountered " << monsters.GetSize() << " monsters!" << endl;
        
        // Display monster stats
        cout << "Monsters:" << endl;
        for (int i = 0; i < monsters.GetSize(); i++) {
            cout << "  Monster " << (i + 1) << ": "
                 << "HP=" << monsters.GetTeam()[i].GetHP()
                 << ", ATK=" << monsters.GetTeam()[i].GetATK() << endl;
        }
        cout << endl;
        
        // Simulate a battle round
        cout << "=== Battle Round ===" << endl;
        monsters.AttackParty(playerParty);
        
        // Show results
        cout << "After battle:" << endl;
        cout << "Party status:" << endl;
        for (int i = 0; i < playerParty.GetSize(); i++) {
            cout << "  Character " << (i + 1) << ": "
                 << "HP=" << playerParty.GetTeam()[i].GetHP()
                 << " (" << (playerParty.GetTeam()[i].isAlive() ? "Alive" : "Dead") << ")"
                 << endl;
        }
        cout << endl;
        
        cout << "Monster status:" << endl;
        for (int i = 0; i < monsters.GetSize(); i++) {
            cout << "  Monster " << (i + 1) << ": "
                 << "HP=" << monsters.GetTeam()[i].GetHP()
                 << " (" << (monsters.GetTeam()[i].isAlive() ? "Alive" : "Dead") << ")"
                 << endl;
        }
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
