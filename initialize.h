#ifndef INITIALIZE_H
#define INITIALIZE_H

#include "load.h"


bool isstairblocked_bywall(int stairIndex) 
{
    int startFloor = stairs[stairIndex].startfloor;
    int startWidth = stairs[stairIndex].startwidth;
    int startLength = stairs[stairIndex].startlength;
    int endFloor = stairs[stairIndex].endfloor;
    int endWidth = stairs[stairIndex].endwidth;
    int endLength = stairs[stairIndex].endlength;
    
    // check if either end would be placed on a wall
    for (int w = 0; w < numofwalls; w++) 
    {
        // check start 
        if (walls[w].floor == startFloor) 
        {
            if (walls[w].startlength == walls[w].endlength) // vertical wall
            { 
                int wallX = walls[w].startlength;
                if (wallX == startLength && startWidth >= walls[w].startwidth && startWidth <= walls[w].endwidth) 
                {
                    return true; 
                }
            } 
            else if (walls[w].startwidth == walls[w].endwidth)  // horizontal wall
            {
                int wallY = walls[w].startwidth;
                if (wallY == startWidth && startLength >= walls[w].startlength && startLength <= walls[w].endlength) 
                {
                    return true; 
                }
            }
        }
        
        // check end
        if (walls[w].floor == endFloor) 
        {
            if (walls[w].startlength == walls[w].endlength) // v
            { 
                int wallX = walls[w].startlength;
                if (wallX == endLength && endWidth >= walls[w].startwidth && endWidth <= walls[w].endwidth) 
                {
                    return true;
                }
            } 
            else if (walls[w].startwidth == walls[w].endwidth) // h
            { 
                int wallY = walls[w].startwidth;
                if (wallY == endWidth && endLength >= walls[w].startlength && endLength <= walls[w].endlength) 
                {
                    return true; 
                }
            }
        }
    }
    
    return false; 
}

bool isvalidstair(int i) 
{
    
    if (isSTAIRnFLAG_positionvalid(stairs[i].startfloor, stairs[i].startwidth, stairs[i].startlength) == false ||
        isSTAIRnFLAG_positionvalid(stairs[i].endfloor, stairs[i].endwidth, stairs[i].endlength) == false ||
        stairs[i].startfloor == stairs[i].endfloor) 
    {
        return false;
    }
    
    if (isstairblocked_bywall(i)) 
    {
        return false;
    }
    
    return true;
}

bool isvalidpole(int i) 
{
    if (isPOLE_positionvalid(poles[i].startfloor, poles[i].width, poles[i].length) == false ||
    isPOLE_positionvalid(poles[i].endfloor, poles[i].width, poles[i].length) == false ||
    (poles[i].startfloor == poles[i].endfloor)) 
    {
        return false;
    }
    return true;
}

bool isvalidwall(int i) 
{
    if(((walls[i].startwidth != walls[i].endwidth) && (walls[i].startlength != walls[i].endlength)) ||
        walls[i].floor < 0 || walls[i].floor >= FLOORS || walls[i].startwidth < 0 || walls[i].startwidth >= WIDTH ||
        walls[i].endwidth < 0 || walls[i].endwidth >= WIDTH || walls[i].startlength < 0 || walls[i].startlength >= LENGTH ||
        walls[i].endlength < 0 || walls[i].endlength >= LENGTH)
    {
        return false;
    }
    return true;
}

void initializecells() 
{
    int index = 0;

    for (int f = 0; f < FLOORS; f++) 
    {
        for (int w = 0; w < WIDTH; w++) 
        {
            for (int l = 0; l < LENGTH; l++) 
            {
                block[index].floor = f;
                block[index].width = w;
                block[index].length = l;
                block[index].celltype = '\0'; 
                block[index].ispolehere = false;
                block[index].isstairhere = false;
                block[index].isflaghere = false;
                block[index].consumable_value = 0;
                block[index].bonus_value = 0;
                block[index].multiplier = 0;
                index++;
            }
        }
    }

    // F & x
    index = 0;
    for (int f = 0; f < FLOORS; f++) 
    {
        for (int w = 0; w < WIDTH; w++) 
        {
            for (int l = 0; l < LENGTH; l++) 
            {
                if (f == 1 && w < 6 && l >= 8 && l <= 16) 
                {
                    block[index].celltype = 'x'; // second floor unavailable area
                }
                else if (f == 2 && (l < 8 || l > 16)) 
                {
                    block[index].celltype = 'x'; // third floor unavailable area
                }
                else if (f == flag.floor && w == flag.width && l == flag.length) 
                {
                    block[index].celltype = 'F'; 
                    block[index].isflaghere = true;
                }
                index++;
            }       
        }
    }
    printf("\n");
    // walls
    for (int i = 0; i < numofwalls; i++) 
    {
        if (isvalidwall(i)) 
        {
            if (walls[i].startlength == walls[i].endlength) // vertical
            { 
                int wallX = walls[i].startlength;
                for (int l = walls[i].startwidth; l <= walls[i].endwidth; l++) 
                {
                    int wall_idx = walls[i].floor * (WIDTH * LENGTH) + l * LENGTH + wallX;
                    if (wall_idx >= 0 && wall_idx < TOTALCELLS) 
                    {
                        if (block[wall_idx].celltype != 'x') 
                        {
                            block[wall_idx].celltype = 'W';
                        }
                    }
                }
                printf("> Valid vertical wall marked on floor %d from [%d,%d] to [%d,%d]\n", walls[i].floor, walls[i].startwidth, wallX, walls[i].endwidth, wallX);
            }
            else if (walls[i].startwidth == walls[i].endwidth) // horizontal
            {
                int wallY = walls[i].startwidth;
                for (int w = walls[i].startlength; w <= walls[i].endlength; w++) 
                {
                    int wall_idx = walls[i].floor * (WIDTH * LENGTH) + wallY * LENGTH + w;
                    if (wall_idx >= 0 && wall_idx < TOTALCELLS) 
                    {
                        if (block[wall_idx].celltype != 'x') 
                        {
                            block[wall_idx].celltype = 'W';
                        }
                    }
                }
                printf("> Valid horizontal wall marked on floor %d from [%d,%d] to [%d,%d]\n", walls[i].floor, wallY, walls[i].startlength, wallY, walls[i].endlength);
            }
        } 
        else 
        {
            printf("> Invalid wall skipped on floor %d from [%d,%d] to [%d,%d]\n",  walls[i].floor, walls[i].startwidth, walls[i].startlength, 
                                                                                walls[i].endwidth, walls[i].endlength);
        }
    }
    printf("\n");
    // stair
    for (int i = 0; i < numofstairs; i++) 
    {
        if (isvalidstair(i)) 
        {
            int start_idx = stairs[i].startfloor * (WIDTH * LENGTH) + stairs[i].startwidth * LENGTH + stairs[i].startlength;
            int end_idx = stairs[i].endfloor * (WIDTH * LENGTH) + stairs[i].endwidth * LENGTH + stairs[i].endlength;
            
            if (start_idx < 0 || start_idx >= TOTALCELLS || end_idx < 0 || end_idx >= TOTALCELLS) 
            {
                printf("> Stair index out of bounds and is skipped: [%d,%d,%d] to [%d,%d,%d]\n", stairs[i].startfloor, stairs[i].startwidth, stairs[i].startlength, 
                                                                                            stairs[i].endfloor, stairs[i].endwidth, stairs[i].endlength);
                continue;
            }
            // block if on W or x
            if (block[start_idx].celltype == 'W' || block[start_idx].celltype == 'x' || 
                block[end_idx].celltype == 'W' || block[end_idx].celltype == 'x') 
            {
                printf("> Stair conflicts with wall/unavailable area and is skipped: [%d,%d,%d] to [%d,%d,%d]\n", stairs[i].startfloor, stairs[i].startwidth, stairs[i].startlength, 
                                                                                            stairs[i].endfloor, stairs[i].endwidth, stairs[i].endlength);
                continue;
            }
            
            if (block[start_idx].celltype != 'F') 
            {
                block[start_idx].celltype = 'S';
            }
            if (block[end_idx].celltype != 'F') 
            {
                block[end_idx].celltype = 'S';
            }
            
            block[start_idx].isstairhere = true;
            block[end_idx].isstairhere = true;
            
            printf("> Valid stair marked at [%d,%d,%d] to [%d,%d,%d]", stairs[i].startfloor, stairs[i].startwidth, stairs[i].startlength, 
                                                                                            stairs[i].endfloor, stairs[i].endwidth, stairs[i].endlength);
            
            // stair on flag
            if (block[start_idx].celltype == 'F') 
            {
                printf(" (START on FLAG)");
            }
            if (block[end_idx].celltype == 'F') 
            {
                printf(" (END on FLAG)");
            }
            printf("\n");
        } 
        else 
        {
            printf("> Invalid stair skipped: [%d,%d,%d] to [%d,%d,%d]\n", stairs[i].startfloor, stairs[i].startwidth, stairs[i].startlength, 
                                                                                            stairs[i].endfloor, stairs[i].endwidth, stairs[i].endlength);
        }
    }
    printf("\n");

    // poles
    for (int i = 0; i < numofpoles; i++) 
    {
        if (isvalidpole(i)) 
        {
            bool poleBlocked = false;
            for (int f = poles[i].startfloor; f <= poles[i].endfloor; f++) 
            {
                int pole_idx = f * (WIDTH * LENGTH) + poles[i].width * LENGTH + poles[i].length;
                if (pole_idx < 0 || pole_idx >= TOTALCELLS) 
                {
                    printf("> Pole index out of bounds and is skipped: [%d, %d} floors %d to %d\n", poles[i].width, poles[i].length, poles[i].startfloor, 
                                                                                                        poles[i].endfloor);
                    poleBlocked = true;
                    break;
                }
               
                // block if on W, x
                if (block[pole_idx].celltype == 'W' || block[pole_idx].celltype == 'x') 
                {
                    printf("> Pole conflicts with wall/unavailable area and is skipped: [%d, %d] floors %d-%d\n", poles[i].width, poles[i].length, 
                                                                                                        poles[i].startfloor, poles[i].endfloor);
                    poleBlocked = true;
                    break;
                }
            }
            
            if (!poleBlocked) 
            {
                bool poleonFlag = false;
                for (int f = poles[i].startfloor; f <= poles[i].endfloor; f++) 
                {
                    int pole_idx = f * (WIDTH * LENGTH) + poles[i].width * LENGTH + poles[i].length;
                    
                    if (block[pole_idx].celltype != 'F') 
                    {
                        block[pole_idx].celltype = 'P';
                    }
                    else 
                    {
                        poleonFlag = true;
                    }
                    
                    block[pole_idx].ispolehere = true;
                }
                
                printf("> Valid pole marked at [%d, %d] floors %d to %d.\n", poles[i].width, poles[i].length, poles[i].startfloor, poles[i].endfloor);
                
                if (poleonFlag) 
                {
                    printf(" (includes FLAG cell)");
                }
            }
        } 
        else 
        {
            printf("> Invalid pole skipped at [%d, %d] floors %d to %d\n", poles[i].width, poles[i].length, poles[i].startfloor, poles[i].endfloor);
        }
    }

    // other
    index = 0;
    for (int f = 0; f < FLOORS; f++) 
    {
        for (int w = 0; w < WIDTH; w++) 
        {
            for (int l = 0; l < LENGTH; l++) 
            {
                if (block[index].celltype == '\0') 
                {
                    if (f == 0 && w >= 6 && l >= 8 && l <= 16) 
                    {
                        block[index].celltype = 's'; // start area
                    } 
                    else if (f == 0 && w == 9 && l == 19) 
                    {
                        block[index].celltype = 'E'; // entrance to Bhawana
                    }
                    else if (f == 0 && w > 6 && l >= 21) 
                    {
                        block[index].celltype = 'B'; // bhawana
                    }
                    else if (f == 0 && ((w > 5 && l == 20) || (l > 19 && w == 6))) 
                    {       
                        block[index].celltype = 'W'; // wall arround bhawana
                    }                    
                    else 
                    {
                        block[index].celltype = 'a'; // available
                    }
                }                
                index++;
            }
        }
    }
    
    printf("\n^ Cells initialized ^\n");
}

void printmaze() 
{
    for (int f = 0; f < FLOORS; f++) 
    {
        printf("Floor %d:\n", f);
        for (int w = 0; w < WIDTH; w++) 
        {
            for (int l = 0; l < LENGTH; l++) 
            {
                int idx = f * (WIDTH * LENGTH) + w * LENGTH + l;
                printf("%c ", block[idx].celltype);
            }
            printf("\n");
        }
        printf("\n");
    }
}

void initplayers() 
{
    // Player A
    player[0].name = 'A';
    player[0].startwidth = 6;
    player[0].startlength = 12;
    player[0].currentfloor = 0;
    player[0].currentwidth = 6;
    player[0].currentlength = 12;
    player[0].outwidth = 5;
    player[0].outlength = 12;
    player[0].direction = 'N';
    player[0].movementpoints = 100;
    player[0].inmaze = false;
    player[0].instartingarea = true;
    player[0].reachedFlag = false;
    player[0].throwcount = 0; 
    player[0].foodpoisoned = false;
    player[0].disoriented = false;
    player[0].triggered = false;

    // Player B
    player[1].name = 'B';   
    player[1].startwidth = 9;
    player[1].startlength = 8;
    player[1].currentfloor = 0;
    player[1].currentwidth = 9;
    player[1].currentlength = 8;
    player[1].outwidth = 9; 
    player[1].outlength = 7;
    player[1].direction = 'W';
    player[1].movementpoints = 100;
    player[1].inmaze = false;
    player[1].instartingarea = true;
    player[1].reachedFlag = false;
    player[1].throwcount = 0; 
    player[1].foodpoisoned = false;
    player[1].disoriented = false;
    player[1].triggered = false;

    // Player C
    player[2].name = 'C';
    player[2].startwidth = 9;
    player[2].startlength = 16;
    player[2].currentfloor = 0;
    player[2].currentwidth = 9;
    player[2].currentlength = 16;
    player[2].outwidth = 9;
    player[2].outlength = 17;
    player[2].direction = 'E';
    player[2].movementpoints = 100;
    player[2].inmaze = false;
    player[2].instartingarea = true;
    player[2].reachedFlag = false;
    player[2].throwcount = 0; 
    player[2].foodpoisoned = false;
    player[2].disoriented = false;
    player[2].triggered = false;
}

int dieRoll() 
{
    return (rand() % 6) + 1; 
}

char directionRoll() 
{
    int face = rand() % 6 + 1;
    switch(face) 
    {
        case 2: return 'N';
        case 3: return 'E';
        case 4: return 'S';
        case 5: return 'W';
        default: return '\0'; // same dir
    }
}

#endif