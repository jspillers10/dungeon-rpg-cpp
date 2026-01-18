# Dungeon RPG Game

A text-based dungeon RPG game implemented in C++ featuring procedurally generated dungeons, turn-based combat, and dynamic party management.

## Project Overview

This project demonstrates object-oriented programming principles through a dungeon crawler game. The game generates random dungeon layouts populated with monsters and treasure, manages character parties with dynamic resizing, and simulates combat encounters.

## Features

- Procedurally generated dungeon boards with walls, entrance, monsters, and treasure
- Dynamic party management with runtime resizing
- Monster parties with varied sizes and stats
- Turn-based combat system with damage calculation
- Proper memory management with no memory leaks
- Clean object-oriented design with encapsulation

## Class Architecture

### DungeonBoard
Represents the game environment with procedurally generated layout.

**Key Features:**
- Configurable board size (default 10x10)
- Random entrance placement on one of four walls
- Collision detection for entity placement
- Visual representation with ASCII characters

**Board Legend:**
- `-` and `|` : Walls
- `X` : Entrance
- `M` : Monster
- `T` : Treasure
- ` ` : Empty space

### Character
Represents individual party members with combat stats.

**Attributes:**
- HP (Health Points): 80-100
- ATK (Attack Power): 5-10

**Methods:**
- `isAlive()`: Check if character has positive HP
- `TakeDamage(int)`: Reduce HP by damage amount
- `GetHP()`, `GetATK()`: Accessor methods

### Party
Manages a group of characters with dynamic sizing.

**Features:**
- Initial size of 2 characters
- Maximum size of 5 characters
- Dynamic array resizing for adding/removing units
- Loot tracking system
- Automatic removal of dead characters

**Key Methods:**
- `AddUnit()`: Add new character (if room available)
- `RemoveUnit(int)`: Remove character at index
- `RemoveDeadUnits()`: Clean up fallen characters
- `AddLoot()`: Increase loot counter

### Monster
Represents individual enemy units with combat stats.

**Attributes:**
- HP (Health Points): 20-40
- ATK (Attack Power): 1-6

**Methods:**
Similar to Character class for consistent interface.

### MonsterParty
Manages groups of monsters with dynamic sizing.

**Features:**
- Random initial size (1-5 monsters)
- Maximum size of 5 monsters
- Dynamic array management
- Combat coordination with party

**Key Methods:**
- `AddMob()`: Add new monster
- `RemoveMob(int)`: Remove monster at index
- `RemoveDeadMobs()`: Clean up defeated monsters
- `AttackParty(Party&)`: Execute combat round

## Compilation

### Standard Compilation
```bash
g++ -std=c++11 -Wall -Wextra -o rpg_game Game.cpp RPG.cpp
```

### With Debugging Symbols
```bash
g++ -std=c++11 -Wall -Wextra -g -o rpg_game Game.cpp RPG.cpp
```

### With Optimizations
```bash
g++ -std=c++11 -Wall -Wextra -O2 -o rpg_game Game.cpp RPG.cpp
```

## Usage

### Running the Game
```bash
./rpg_game
```

### Example Output
```
=== Dungeon RPG Game ===

Dungeon Layout:
X = Entrance, M = Monster, T = Treasure

-  -  -  -  -  -  -  -  -  -  
|     T                    |  
|                       T  |  
|        T        M        |  
|              T           |  
|                 T        X  
|                          |  
|                          |  
|                          |  
-  -  -  -  -  -  -  -  -  -  

Party created with 2 characters
Starting loot: 4

Party Members:
  Character 1: HP=80, ATK=6
  Character 2: HP=93, ATK=7

Encountered 1 monsters!
Monsters:
  Monster 1: HP=35, ATK=4

=== Battle Round ===
After battle:
Party status:
  Character 1: HP=80 (Alive)
  Character 2: HP=89 (Alive)

Monster status:
  Monster 1: HP=28 (Alive)
```

## Implementation Details

### Memory Management

The game uses proper C++ memory management with:
- Dynamic array allocation/deallocation
- Copy prevention for complex objects
- Proper cleanup in destructors
- No memory leaks (verified with valgrind)

### Dynamic Array Resizing

When adding or removing units:
1. Allocate new array of correct size
2. Copy existing elements to new array
3. Delete old array
4. Update pointer and size

This ensures no memory leaks while maintaining data integrity.

### Combat System

Combat follows this sequence:
1. Random monster selects random party member as target
2. Monster deals damage based on ATK stat
3. If target survives, they counter-attack
4. Damage reduces HP, minimum of 0

### Procedural Generation

Dungeon layout generation:
1. Create border walls
2. Randomly select wall for entrance
3. Place entrance with proper wall character
4. Find empty spaces for loot (with collision detection)
5. Find empty spaces for monsters (with collision detection)

## Technical Challenges Addressed

### Original Implementation Issues

The original code contained several critical bugs:

1. **Uninitialized Variables**: MonsterParty used uninitialized `size` variable
2. **Memory Leaks**: AddUnit/AddMob leaked memory on every call
3. **Out-of-Bounds Access**: Array operations used incorrect indices
4. **Broken Combat**: Attack logic had multiple logic errors
5. **Missing Return Values**: Stream operator didn't return value
6. **No Header Guards**: Could cause multiple definition errors

### Solutions Implemented

1. **Proper Initialization**: All variables initialized before use
2. **Correct Dynamic Allocation**: Fixed array resizing logic
3. **Bounds Checking**: Validate indices before array access
4. **Fixed Combat Logic**: Corrected random number generation and damage application
5. **Complete Functions**: All functions return appropriate values
6. **Header Protection**: Added include guards

## Testing

### Memory Leak Testing
```bash
valgrind --leak-check=full --show-leak-kinds=all ./rpg_game
```

Expected result: "All heap blocks were freed -- no leaks are possible"

### Boundary Testing
- Empty parties (size 0)
- Full parties (size 5)
- Single-unit operations
- Rapid add/remove cycles

### Combat Testing
- Characters with 0 HP
- Empty monster parties
- Multiple combat rounds

## Code Quality

### Compilation Warnings
Code compiles cleanly with strict warning flags:
```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic -o rpg_game Game.cpp RPG.cpp
```

### Coding Standards
- Consistent naming conventions
- Proper const-correctness
- Clear method names describing actions
- Comprehensive parameter validation
- Defensive programming practices

## Future Enhancements

Potential improvements for expanded version:
- Interactive gameplay with user input
- Multiple dungeon levels
- Character classes with unique abilities
- Equipment and inventory systems
- Save/load game state
- More complex combat mechanics
- Pathfinding for dungeon navigation
- Quest system

## Build System

### Makefile
```makefile
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = rpg_game
SOURCES = Game.cpp RPG.cpp
HEADERS = RealRPG.h

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET)

test: $(TARGET)
	./$(TARGET)

memtest: $(TARGET)
	valgrind --leak-check=full ./$(TARGET)
```

## Author

Jake Spillers  
Cyber Security Specialist

## Course Information

Computer Science - Object-Oriented Programming

---

Built with C++11  
Refined for professional portfolio presentation
