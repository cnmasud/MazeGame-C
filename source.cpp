#include <stdio.h>
#include <string.h>
#include <windows.h> // Required for Beep(), MessageBox(), system()
#include <conio.h>   // Required for getch()

#define N 15
#define MAX_LEVELS 5

// --- Global Variables ---
int x, y; // Player's coordinates
int currentLevel = 1; // Tracks the current level 
int map[N][N]; // The main game map that will be loaded with a level

// --- Map Definitions for 5 Levels --- 
// 0 = Path, 1 = Wall, 3 = Player, 4 = Exit

int map1[N][N] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 4, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

int map2[N][N] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 3, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 4, 1},
    {1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

int map3[N][N] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1},
    {1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 1, 0, 1, 4, 1, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

int map4[N][N] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 3, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1},
    {1, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

int map5[N][N] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 3, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 4, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

// --- Function Declarations ---
void print();
void find();
void loadLevel();
int move();
int Up();
int Down();
int Right();
int Left();

// --- Main Function: Game Entry Point ---
int main() {
    int flag = 0;		
    system("color 0A"); //------------------------------CHANGED COLOR------------
    loadLevel(); // Load the first level

    // Main game loop 
    while (1) {
        print(); // Refresh the display first
        flag = move();
        if (flag == 1 || flag == -1) // Exit loop if game ends (win or quit)
            return 0;
    }
    return 0;
}

// --- Function Definitions ---

// Loads the map for the current level
void loadLevel() {
    int(*source_map)[N];
    switch (currentLevel) {
        case 1: source_map = map1; break;
        case 2: source_map = map2; break;
        case 3: source_map = map3; break;
        case 4: source_map = map4; break;
        case 5: source_map = map5; break;
        default: source_map = map1; break; // Should not happen
    }
    // Copy the selected level map into the active game map
    memcpy(map, source_map, N * N * sizeof(int));
    find(); // Find the player's starting position in the new map
}

// Locate the player's position on the map 
void find() {
    int i = 0, j = 0;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (map[i][j] == 3) {
                x = i;
                y = j;
                return; // Exit once found
            }
        }
    }
}

// Handle player movement and game state 
int move() {
    int flag = 0;
    // Get player input for movement
    switch (getch()) { //----------------Changed Controler--------------
        case 72: flag = Up(); break;    // Up arrow key
        case 75: flag = Left(); break;  // Left arrow key
        case 80: flag = Down(); break;  // Down arrow key
        case 77: flag = Right(); break; // Right arrow key
        case 27: return -1;             // Escape key to exit
    }

    // Check if the level is complete
    if (flag == 1) {
        if (currentLevel < MAX_LEVELS) {
            currentLevel++;
            MessageBox(0, TEXT("Level Complete!"), TEXT("Success"), MB_OK | MB_ICONINFORMATION);
            loadLevel(); // Load the next level
        } else {
            print(); // Show the final state
            MessageBox(0, TEXT("YOU HAVE ESCAPED ALL LEVELS!"), TEXT("YOU WIN!"), MB_OK);
            return 1; // Return 1 to end the game
        }
    } else if (flag == 2) { // Wall hit sound
         Beep(750, 150);
    }
    
    find();
    return 0; // Continue game
}

// Move the player up 
int Up() {
    if (x > 0) { // Check boundary
        if (map[x - 1][y] == 0) { // Can move into empty space
            map[x - 1][y] = 3;
            map[x][y] = 0;
            x--; // FIX: Update the player's x coordinate
        } else if (map[x - 1][y] == 1) { // Hits a wall
            Beep(750, 150);
        } else if (map[x - 1][y] == 4) { // Reached exit
            return 1;
        }
    }
    return 0;
}

// Move the player down 
int Down() {
    if (x < N - 1) {
        if (map[x + 1][y] == 0) {
            map[x + 1][y] = 3;
            map[x][y] = 0;
            x++; // FIX: Update the player's x coordinate
        } else if (map[x + 1][y] == 1) {
            Beep(750, 150);
        } else if (map[x + 1][y] == 4) {
            return 1;
        }
    }
    return 0;
}

// Move the player right 
int Right() {
    if (y < N - 1) {
        if (map[x][y + 1] == 0) {
            map[x][y + 1] = 3;
            map[x][y] = 0;
            y++; // FIX: Update the player's y coordinate
        } else if (map[x][y + 1] == 1) {
            Beep(750, 150);
        } else if (map[x][y + 1] == 4) {
            return 1;
        }
    }
    return 0;
}

// Move the player left 
int Left() {
    if (y > 0) {
        if (map[x][y - 1] == 0) {
            map[x][y - 1] = 3;
            map[x][y] = 0;
            y--; // FIX: Update the player's y coordinate
        } else if (map[x][y - 1] == 1) {
            Beep(750, 150);
        } else if (map[x][y - 1] == 4) {
            return 1;
        }
    }
    return 0;
}

// Display the game map 
void print() {
    system("cls");
    printf("--- MAZE GAME ---\n");
    printf("Level: %d / %d\n", currentLevel, MAX_LEVELS);
    printf("Use WASD to move. Press ESC to quit.\n\n");

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            // Task 3: Modify shapes of walls, player, and exit 
            if (map[i][j] == 0)
                printf("  "); // Empty space
            else if (map[i][j] == 1)
                printf("%c%c", 219, 219); // Wall-----------------(changed)-----------
            else if (map[i][j] == 3)
                printf(" %c", 2); // Player-----------------(changed)------
            else if (map[i][j] == 4)
                printf(" $"); // Target/Exit
        }
        printf("\n");
    }
}
