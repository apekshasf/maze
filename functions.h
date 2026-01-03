#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdlib.h>
#include "initialize.h"

// get next position from current position and direction
void getnextposition(int currentFloor, int currentWidth, int currentLength, char direction, int *nextFloor, int *nextWidth, int *nextLength) 
{
    *nextFloor = currentFloor;
    *nextWidth = currentWidth;
    *nextLength = currentLength;
    
    switch(direction) 
    {
        case 'N': 
                (*nextWidth)--; 
                break;
        case 'S': 
                (*nextWidth)++; 
                break;
        case 'E': 
                (*nextLength)++; 
                break;
        case 'W': 
                (*nextLength)--; 
                break;
        default: 
                break; // same direction
    }
}

bool isvalidposition(int floor, int width, int length) 
{
    if (floor >= 0 && floor < FLOORS && width >= 0 && width < WIDTH && length >= 0 && length < LENGTH)
    {
        return true;
    }
    return false;
}

int cellindex(int floor, int width, int length) 
{
    if (!isvalidposition(floor, width, length)) 
    {
        return -1; // Invalid index
    }
    return floor * (WIDTH * LENGTH) + width * LENGTH + length;
}

bool iscellblocked(int floor, int width, int length) 
{
    if (!isvalidposition(floor, width, length)) 
    {
        return true;
    }
    
    int index = cellindex(floor, width, length);
    if (index < 0 || index >= TOTALCELLS) 
    {
        return true; 
    }
    
    char cellType = block[index].celltype;
    
    // walls & non-cells
    if(cellType == 'W' || cellType == 'x')
    {
        return true;
    }

    return false; 
}

// getting out of the starting area
bool exitstartingarea(int playerIndex, int dieValue) 
{
    if (!player[playerIndex].instartingarea || dieValue != 6) 
    {
        return false;
    }
    
    player[playerIndex].currentfloor = 0;
    player[playerIndex].currentwidth = player[playerIndex].outwidth;
    player[playerIndex].currentlength = player[playerIndex].outlength;
    player[playerIndex].instartingarea = false;
    player[playerIndex].inmaze = true;
    
    printf("Player %c is at the starting area and rolls 6 on the movement dice and is placed on [%d, %d, %d] cell on the maze!\n", player[playerIndex].name,
                                                player[playerIndex].currentfloor, player[playerIndex].outwidth, player[playerIndex].outlength);
    return true;
}

// stair movement
bool takestair(int playerIndex, int floor, int width, int length) 
{
    int cellIndex = cellindex(floor, width, length);
    
    if (cellIndex < 0 || cellIndex >= TOTALCELLS || !block[cellIndex].isstairhere) 
    {
        return false;
    }
    
    // Find the stair that connects this position
    for (int i = 0; i < numofstairs; i++) 
    {
        int startIndex = cellindex(stairs[i].startfloor, stairs[i].startwidth, stairs[i].startlength);
        int endIndex = cellindex(stairs[i].endfloor, stairs[i].endwidth, stairs[i].endlength);
        
        if (startIndex < 0 || startIndex >= TOTALCELLS || endIndex < 0 || endIndex > TOTALCELLS) 
        {
            continue; 
        }

        // start - end
        if (cellIndex == startIndex) 
        {
            player[playerIndex].currentfloor = stairs[i].endfloor;
            player[playerIndex].currentwidth = stairs[i].endwidth;
            player[playerIndex].currentlength = stairs[i].endlength;
            
            printf("Player %c lands on [%d, %d, %d] which is a stair cell. Player %c takes the stairs and now placed at cell [%d, %d, %d] in floor %d and completes the rest of the movement.\n", 
                                                                player[playerIndex].name, floor, width, length, player[playerIndex].name, 
                                                                stairs[i].endfloor, stairs[i].endwidth, stairs[i].endlength, stairs[i].endfloor);
            
            return true;
        } 
        // end - start
        else if (cellIndex == endIndex) 
        {
            player[playerIndex].currentfloor = stairs[i].startfloor;
            player[playerIndex].currentwidth = stairs[i].startwidth;
            player[playerIndex].currentlength = stairs[i].startlength;

            printf("Player %c lands on [%d, %d, %d] wich is a stair cell. Player %c takes the stairs and now placed at cell [%d, %d, %d] in floor %d and complete the rest of the movement.\n", 
                                                                player[playerIndex].name, floor, width, length, player[playerIndex].name, 
                                                                stairs[i].startfloor, stairs[i].startwidth, stairs[i].startlength, stairs[i].startfloor);
            
            return true;
        }
    }
    return false;
}

// pole movement (downward only)
bool takepole(int playerIndex, int floor, int width, int length) 
{
    int cellIndex = cellindex(floor, width, length);
    
    if (cellIndex < 0 || cellIndex >= TOTALCELLS || !block[cellIndex].ispolehere || floor == 0) 
    {
        return false; 
    }
    
    // higher to lower floor
    for (int i = 0; i < numofpoles; i++) 
    {
        if (poles[i].width == width && poles[i].length == length && floor >= poles[i].startfloor && floor <= poles[i].endfloor) 
        {
            int newFloor = floor - 1;
            if (newFloor >= poles[i].startfloor) 
            {
                player[playerIndex].currentfloor = newFloor;

                printf("Player %c lands on [%d, %d, %d] which is a pole cell. player %c slides down and now placed at cell [%d, %d, %d] in floor %d and completes the rest of the movement. \n", 
                    player[playerIndex].name, floor, width, length, player[playerIndex].name, newFloor, width, length, newFloor);
                
                return true;
            }
        }
    }
    return false;
}

bool flagcell(int floor, int width, int length) 
{
    if (floor == flag.floor && width == flag.width && length == flag.length)
    {
        return true;
    }
    return false;   
}

// when two players are in same cell first one there gets captured
void catchplayer(int movingPlayerIndex, int floor, int width, int length) 
{
    for (int i = 0; i < PLAYERS; i++) 
    {
        if (i != movingPlayerIndex && player[i].inmaze && player[i].currentfloor == floor && 
            player[i].currentwidth == width && player[i].currentlength == length) 
        {
            printf("Player %c who was on the cell [%d, %d, %d] gets captured by Player %c!\n", player[i].name, floor, width, length, player[movingPlayerIndex].name);
            
            // send captured player to the starting area
            player[i].currentfloor = 0;
            player[i].currentwidth = player[i].startwidth;
            player[i].currentlength = player[i].startlength;
            player[i].instartingarea = true;
            player[i].inmaze = false;
            
            printf("Player %c is sent back to starting area!\n", player[i].name);
            break;
        }
    }
}

// Check if player can complete full movement 
bool canmove(int playerIndex, int steps) 
{
    int currentFloor = player[playerIndex].currentfloor;
    int currentWidth = player[playerIndex].currentwidth;
    int currentLength = player[playerIndex].currentlength;
    char direction = player[playerIndex].direction;
    
    // see the entire path
    for (int step = 0; step < steps; step++) 
    {
        int nextFloor, nextWidth, nextLength;

        getnextposition(currentFloor, currentWidth, currentLength, direction, &nextFloor, &nextWidth, &nextLength);
        
        // is next position valid and not blocked
        if (!isvalidposition(nextFloor, nextWidth, nextLength) || iscellblocked(nextFloor, nextWidth, nextLength)) 
        {
            return false;
        }
        // Move to next position
        currentFloor = nextFloor;
        currentWidth = nextWidth;
        currentLength = nextLength;
        
        // stairs and poles check
        int cellIndex = cellindex(currentFloor, currentWidth, currentLength);
        if (cellIndex < 0 || cellIndex >= TOTALCELLS) 
        {
            continue;
        }

        if (block[cellIndex].isstairhere) 
        {
            for (int i = 0; i < numofstairs; i++) 
            {
                int startIndex = cellindex(stairs[i].startfloor, stairs[i].startwidth, stairs[i].startlength);
                int endIndex = cellindex(stairs[i].endfloor, stairs[i].endwidth, stairs[i].endlength);
                
                if (startIndex < 0 || endIndex < 0) 
                {
                    continue;
                }

                if (cellIndex == startIndex) 
                {
                    currentFloor = stairs[i].endfloor;
                    currentWidth = stairs[i].endwidth;
                    currentLength = stairs[i].endlength;
                    break;
                } 
                else if (cellIndex == endIndex) 
                {
                    currentFloor = stairs[i].startfloor;
                    currentWidth = stairs[i].startwidth;
                    currentLength = stairs[i].startlength;
                    break;
                }
            }
        }
        else if (block[cellIndex].ispolehere && currentFloor > 0) 
        {
            for (int i = 0; i < numofpoles; i++) 
            {
                if (poles[i].width == currentWidth && poles[i].length == currentLength &&
                    currentFloor >= poles[i].startfloor && currentFloor <= poles[i].endfloor) 
                {                    
                    int newFloor = currentFloor - 1;
                    if (newFloor >= poles[i].startfloor) 
                    {
                        currentFloor = newFloor;
                    }
                    break;
                }
            }
        }
    }
    
    return true; // Can move
}

// print movement path step by step
void path(int playerIndex, int steps) 
{
    int currentFloor = player[playerIndex].currentfloor;
    int currentWidth = player[playerIndex].currentwidth;
    int currentLength = player[playerIndex].currentlength;
    char direction = player[playerIndex].direction;
    
    printf("Player %c rolls %d on the movement dice and moves %c by %d cells: ", player[playerIndex].name, steps, direction, steps);
    
    for (int step = 0; step < steps; step++) 
    {
        int nextFloor, nextWidth, nextLength;
        getnextposition(currentFloor, currentWidth, currentLength, direction, &nextFloor, &nextWidth, &nextLength);
        
        // Move to next position
        currentFloor = nextFloor;
        currentWidth = nextWidth;
        currentLength = nextLength;
        
        printf(" -> [%d, %d, %d]", currentFloor, currentWidth, currentLength);
        
        // flag check
        if (flagcell(currentFloor, currentWidth, currentLength)) 
        {
            printf(" (FLAG!)");
            break; // player wins
        }
        
        int cellIndex = cellindex(currentFloor, currentWidth, currentLength);
        if (cellIndex < 0 || cellIndex >= TOTALCELLS) 
        {
            continue;
        }
        
        // check for stairs
        if (block[cellIndex].isstairhere) 
        {
            for (int i = 0; i < numofstairs; i++) 
            {
                int startIndex = cellindex(stairs[i].startfloor, stairs[i].startwidth, stairs[i].startlength);
                int endIndex = cellindex(stairs[i].endfloor, stairs[i].endwidth, stairs[i].endlength);
                
                if (startIndex < 0 || endIndex < 0) 
                {
                    continue;
                }
                
                if (cellIndex == startIndex) 
                {
                    currentFloor = stairs[i].endfloor;
                    currentWidth = stairs[i].endwidth;
                    currentLength = stairs[i].endlength;
                    printf(" (STAIR UP) -> [%d, %d, %d]", currentFloor, currentWidth, currentLength);
                    
                    if (flagcell(currentFloor, currentWidth, currentLength)) 
                    {
                        printf(" (FLAG!)");
                        return; 
                    }
                    break;
                } 
                else if (cellIndex == endIndex) 
                {
                    currentFloor = stairs[i].startfloor;
                    currentWidth = stairs[i].startwidth;
                    currentLength = stairs[i].startlength;
                    printf(" (STAIR DOWN) -> [%d, %d, %d]", currentFloor, currentWidth, currentLength);
                    
                    if (flagcell(currentFloor, currentWidth, currentLength)) 
                    {
                        printf(" (FLAG!)");
                        return; 
                    }
                    break;
                }
            }
        }
        // check for poles
        else if (block[cellIndex].ispolehere && currentFloor > 0) 
        {
            for (int i = 0; i < numofpoles; i++) 
            {
                if (poles[i].width == currentWidth && poles[i].length == currentLength &&
                    currentFloor >= poles[i].startfloor && currentFloor <= poles[i].endfloor) 
                {
                    
                    int newFloor = currentFloor - 1;
                    if (newFloor >= poles[i].startfloor) 
                    {
                        currentFloor = newFloor;
                        printf(" (POLE DOWN) -> [%d, %d, %d]", currentFloor, currentWidth, currentLength);
                        
                        if (flagcell(currentFloor, currentWidth, currentLength)) 
                        {
                            printf(" (FLAG!)");
                            return;
                        }
                    }
                    break;
                }
            }
        }
    }
    printf("\n");
}

// move player 
bool moveplayer(int playerIndex, int steps) 
{
    if (!player[playerIndex].inmaze) 
    {
        return false; 
    }
    
    if (!canmove(playerIndex, steps))  
    {
        printf("Player %c rolls %d on the movement dice and cannot move %c. Player remains at [%d, %d, %d].\n", player[playerIndex].name, steps,
                player[playerIndex].direction, player[playerIndex].currentfloor, player[playerIndex].currentwidth, player[playerIndex].currentlength);
        
        return false;
    }
    
    path(playerIndex, steps);
    
    int currentFloor = player[playerIndex].currentfloor;
    int currentWidth = player[playerIndex].currentwidth;
    int currentLength = player[playerIndex].currentlength;
    char direction = player[playerIndex].direction;
    
    // move step by step
    for (int step = 0; step < steps; step++) 
    {
        int nextFloor, nextWidth, nextLength;

        getnextposition(currentFloor, currentWidth, currentLength, direction, &nextFloor, &nextWidth, &nextLength);
        
        currentFloor = nextFloor;
        currentWidth = nextWidth;
        currentLength = nextLength;
        
        // update  position
        player[playerIndex].currentfloor = currentFloor;
        player[playerIndex].currentwidth = currentWidth;
        player[playerIndex].currentlength = currentLength;
        
        // Check for flag 
        if (flagcell(currentFloor, currentWidth, currentLength)) 
        {
            printf("Player %c REACHES THE FLAG and WINS!\n", player[playerIndex].name);
            gameWon = true;
            winner = player[playerIndex].name;
            return true;
        }
        
        // player capture
        catchplayer(playerIndex, currentFloor, currentWidth, currentLength);
        
        // stairs and poles
        if (takestair(playerIndex, currentFloor, currentWidth, currentLength)) 
        {
            currentFloor = player[playerIndex].currentfloor;
            currentWidth = player[playerIndex].currentwidth;
            currentLength = player[playerIndex].currentlength;
            
            if (flagcell(currentFloor, currentWidth, currentLength)) 
            {
                printf("Player %c REACHES THE FLAG and WINS!\n", player[playerIndex].name);
                gameWon = true;
                winner = player[playerIndex].name;
                return true;
            }
        } 
        else if (takepole(playerIndex, currentFloor, currentWidth, currentLength)) 
        {
            currentFloor = player[playerIndex].currentfloor;
            currentWidth = player[playerIndex].currentwidth;
            currentLength = player[playerIndex].currentlength;
            
            if (flagcell(currentFloor, currentWidth, currentLength)) 
            {
                printf("Player %c REACHES THE FLAG and WINS!\n", player[playerIndex].name);
                gameWon = true;
                winner = player[playerIndex].name;
                return true; 
            }
        }
    }
    
    return true;
}

// 4 rounds per player in maze
void changedir(int playerIndex) 
{
    if (player[playerIndex].inmaze && (player[playerIndex].throwcount % 4 == 0) && player[playerIndex].throwcount > 0)    
    {
        char newDirection = directionRoll();
        if (newDirection != '\0') 
        {
            printf("Player %c rolls %c on the direction die, changes direction to %c.\n", player[playerIndex].name, newDirection, newDirection);
            player[playerIndex].direction = newDirection;
        } 
        else 
        {
            printf("Player %c maintains direction %c.\n", player[playerIndex].name, player[playerIndex].direction);
        }
    }
}

// take turns
void playerturn(int playerIndex) 
{
    if (gameWon) 
    {
        return;
    }
    
    printf("\n----- Player %c's turn -----\n", player[playerIndex].name);
    
    int dieValue = dieRoll();
    printf("Player %c rolls: \n", player[playerIndex].name);
    
    // if dieroll is 6
    if (exitstartingarea(playerIndex, dieValue)) 
    {
        return;
    }
    
    if (player[playerIndex].inmaze) 
    {
        player[playerIndex].throwcount++;
        printf("Player %c has been in maze for %d rounds\n", player[playerIndex].name, player[playerIndex].throwcount);
        
        changedir(playerIndex);
        
        // Move player
        moveplayer(playerIndex, dieValue);
    } 
    else 
    {
        printf("Player %c is at the starting area and rolls %d on the movement dice. Cannot enter maze.\n", player[playerIndex].name, dieValue);
    }
}

void game() 
{
    printf("\n###### GAME STATE (Round %d) ######\n", currentRound);
    for (int i = 0; i < PLAYERS; i++) 
    {
        if (player[i].instartingarea) 
        {
            printf("Player %c: Starting area [%d, %d, %d] facing %c\n",player[i].name, 0, player[i].startwidth, player[i].startlength, player[i].direction);
        } 
        else 
        {
            printf("Player %c: [%d, %d, %d] facing %c\n", player[i].name, player[i].currentfloor, player[i].currentwidth, 
                                                    player[i].currentlength, player[i].direction);
        }
    }
    printf("Flag location: [%d, %d, %d]\n", flag.floor, flag.width, flag.length);
    printf("============================\n");
}

void logs()
{
    logfile = fopen("log.txt", "w");
    if (!logfile) 
    {
        fprintf(stderr, "Error opening log file!\n");
        exit(1);
    }

    if (freopen("log.txt", "w", stdout) == NULL) 
    {
        fprintf(stderr, "Error redirecting stdout to log file!\n");
        fclose(logfile);
        exit(1);
    }

    // load
    loadWalls();
    loadStairs();
    loadPoles();    
    loadFlag();

    seed = gettheseed();
    srand(seed);
    if(!seed)
    {
        free (stairs);
        free (poles);
        free (walls);
        
        printf("Cannot read seed from seed.txt\n");
        return;
    }
    else 
    {
    printf("\nGame started with seed: %u\n", seed);
    }
    
    // Initialize 
    initializecells();
    initplayers();
    
    printf("\n==== MAZE LAYOUT ====\n");
    printmaze();

    fclose(logfile);

    #ifdef _WIN32
        freopen("CON", "w", stdout);
    #else
        freopen("/dev/tty", "w", stdout);
    #endif
}

void playgame() 
{
    logs();
    
    printf("\n$$$$  GAME START  $$$$\n");
    game();
    
    while (!gameWon) 
    {
        currentRound++;
        printf("\n\n**** ROUND %d ****\n", currentRound);
        
        for (int i = 0; i < PLAYERS; i++) 
        {
            playerturn(i);
            if (gameWon) 
            {
                break;
            }
        }
        
        game();
    }    
    
    if (gameWon) 
    {
        printf("\n GAME OVER! Player %c WINS! \n", winner);
    }
    
    free (stairs);
    free (poles);
    free (walls);
}

#endif