#ifndef LOAD_H
#define LOAD_H

#include "structs.h"

bool isSTAIRnFLAG_positionvalid(int floor, int width, int length) 
{
    // basic bounds
    if (floor < 0 || floor >= FLOORS || width < 0 || width >= WIDTH || length < 0 || length >= LENGTH) 
    {
        return false;
    }
    if (floor == 0) 
    {
        // bhawana
        if (length >= 20 && width <= 6) 
        {
            return false;
        }
    } 
    else if (floor == 1) 
    {
        // invalid - floor 1
        if ((length >= 8 && length <= 16) && (width < 6)) 
        {
            return false;
        }
    } else if (floor == 2) {
        // invalid - floor 2
        if (length < 8 || length > 16) 
        {
            return false;
        }
    }
    
    return true;
}

bool isPOLE_positionvalid(int floor, int width, int length) 
{
    // basic bounds
    if (floor < 0 || floor >= FLOORS || width < 0 || width >= WIDTH || length < 0 || length >= LENGTH) 
    {
        return false;
    } 
    //floor 1 - valid for all within bounds

    else if (floor == 1) 
    {
        // invalid - floor 2
        if ((length >= 8 && length <= 16) && (width < 6)) 
        {
            return false;
        }
    } 
    else if (floor == 2) 
    {
        // invalid - floor 3
        if (length < 8 || length > 16) 
        {
            return false;
        }
    }
    
    return true;
}

void loadStairs() 
{
    FILE *file = fopen("stairs.txt", "r");
    if (!file) 
    {
        printf("Error opening stairs.txt\n");
        exit(1);
    }

    int lines = 0;
    int fake[6]; // temporary storage to count valid lines

    // Count the number of lines
    while (fscanf(file, " [%d, %d, %d, %d, %d, %d] ", &fake[0], &fake[1], &fake[2], &fake[3], &fake[4], &fake[5]) == 6) 
    {
        lines++;
    }

    // allocate exact amount
    stairs = malloc(lines * sizeof(stair));

    if (!stairs) 
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    rewind(file); // reset file pointer to beginning

    int count = 0;
    while (fscanf(file, " [%d, %d, %d, %d, %d, %d] ", &stairs[count].startfloor, &stairs[count].startwidth, &stairs[count].startlength,
                                                    &stairs[count].endfloor, &stairs[count].endwidth, &stairs[count].endlength) == 6) 
    {
        // Validate stair
        bool isValid = true;
        
        if (stairs[count].startfloor == stairs[count].endfloor) 
        {
            isValid = false;
        }        
        // validate start position
        if (isValid && !isSTAIRnFLAG_positionvalid(stairs[count].startfloor, stairs[count].startwidth, stairs[count].startlength)) 
        {
            isValid = false;
        }        
        // validate end position
        if (isValid && !isSTAIRnFLAG_positionvalid(stairs[count].endfloor, stairs[count].endwidth, stairs[count].endlength)) 
        {
            isValid = false;
        }
        
        if (!isValid) 
        {
            printf("Invalid stair : [%d,%d,%d] to [%d,%d,%d]\n", stairs[count].startfloor, stairs[count].startwidth, stairs[count].startlength,
                                                                    stairs[count].endfloor, stairs[count].endwidth, stairs[count].endlength);
            continue; // skip invalid stair
        } 
        else 
        {
            count++;
        }
    }

    fclose(file);
    numofstairs = count;
    printf("Loaded %d stairs from stairs.txt\n", numofstairs);
    printf("\n");
}

void loadPoles() {
    FILE *file = fopen("poles.txt", "r");
    if (!file) 
    {
        printf("Error opening poles.txt\n");
        exit(1);
    }

    int lines = 0;
    int fake[4]; 

    while (fscanf(file, " [%d, %d, %d, %d] ", &fake[0], &fake[1], &fake[2], &fake[3]) == 4) 
    {
        lines++;
    }

    poles = malloc(lines * sizeof(pole));
    if (!poles) 
    {
        printf("Memory allocation for poles failed\n");
        exit(1);
    }

    rewind(file); 

    int count = 0;
    while (fscanf(file, " [%d, %d, %d, %d] ", &poles[count].startfloor, &poles[count].endfloor, &poles[count].width, &poles[count].length) == 4) 
    {        
        // validate pole
        bool isValid = true;
        
        if (poles[count].startfloor == poles[count].endfloor) 
        {
            isValid = false;
        }        
        // start of the pole
        if (isValid && !isPOLE_positionvalid(poles[count].startfloor, poles[count].width, poles[count].length)) 
        {
            isValid = false;
        }        
        // end
        if (isValid && !isPOLE_positionvalid(poles[count].endfloor, poles[count].width, poles[count].length)) 
        {
            isValid = false;
        }
        
        if (!isValid) 
        {
            printf("Invalid pole at [%d, %d] floor %d to %d.\n", poles[count].width, poles[count].length, 
                                                                            poles[count].startfloor, poles[count].endfloor);
            continue; 
        } 
        else 
        {
            count++;
        }
    }

    fclose(file);
    numofpoles = count;
    printf("Loaded %d poles from poles.txt\n", numofpoles);
    printf("\n");
}

void loadWalls() {
    FILE *file = fopen("walls.txt", "r");
    if (!file) 
    {
        printf("Error opening walls.txt\n");
        exit(1);
    }

    int lines = 0;
    int fake[5]; 

    while (fscanf(file, " [%d, %d, %d, %d, %d] ", &fake[0], &fake[1], &fake[2], &fake[3], &fake[4]) == 5) 
    {
        lines++;
    }

    walls = malloc(lines * sizeof(wall));
    if (!walls) 
    {
        printf("Memory allocation for walls failed\n");
        exit(1);
    }

    rewind(file); 

    int count = 0;
    while (fscanf(file, " [%d, %d, %d, %d, %d] ", &walls[count].floor, &walls[count].startwidth, &walls[count].startlength,
                                                &walls[count].endwidth, &walls[count].endlength) == 5) 
    {        
        // validate the wall 
            if (((walls[count].startwidth != walls[count].endwidth) && (walls[count].startlength != walls[count].endlength)) ||
            walls[count].floor < 0 || walls[count].floor >= FLOORS || walls[count].startwidth < 0 || walls[count].startwidth >= WIDTH ||
            walls[count].endwidth < 0 || walls[count].endwidth >= WIDTH || walls[count].startlength < 0 || walls[count].startlength >= LENGTH ||
            walls[count].endlength < 0 || walls[count].endlength >= LENGTH) 
                {
                    printf("Invalid wall at [%d, %d, %d, %d, %d].\n", walls[count].floor, walls[count].startwidth, walls[count].startlength,
                                                                                 walls[count].endwidth, walls[count].endlength);
                    continue; 
                } 
                else 
                {
                    count++;
                }
    }

    fclose(file);
    numofwalls = count;
    printf("Loaded %d walls from walls.txt\n", numofwalls);
    printf("\n");
}

int loadFlag() {
    FILE *file = fopen("flag.txt", "r");
    if (!file) 
    {
        printf("Error opening flag.txt\n");
        exit(1);
    }

    if (fscanf(file, " [%d, %d, %d] ", &flag.floor, &flag.width, &flag.length) != 3 || (!isSTAIRnFLAG_positionvalid(flag.floor, flag.width, flag.length)))
    {
        printf ("Error reading flag data\n");
        fclose(file);
        exit(1);
    }
    fclose(file);
    printf("Loaded flag at [%d, %d, %d] from flag.txt\n", flag.floor, flag.width, flag.length);   
    printf("\n");
    return 0;
}

int gettheseed() 
{
    FILE *file = fopen("seed.txt", "r");
    if (!file) 
    {
        printf("Error opening seed.txt\n");
        exit(1);
    }

    fscanf(file, "%u", &seed);
    fclose(file);
    return seed;
}

#endif 