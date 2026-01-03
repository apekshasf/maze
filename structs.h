#ifndef STRUCTS_H
#define STRUCTS_H

#include <stdio.h>
#include <stdbool.h>

#define FLOORS 3
#define PLAYERS 3
#define WIDTH 10
#define LENGTH 25
#define TOTALCELLS (FLOORS * WIDTH * LENGTH)

typedef struct 
{
    int floor, width, length;
    char celltype; // 'a' for available, 'x' for not a cell, 'S' for stair, 'P' for pole, 'W' for wall, 'F' for flag, 'B' for Bhawana, 'E' for Entrance to Bhawana, 's' for starting area
    bool ispolehere, isstairhere, isflaghere;
    int consumable_value; 
    int bonus_value;
    int multiplier;
} cell;

typedef struct 
{
    int currentfloor, currentwidth, currentlength;
    int startwidth, startlength, outwidth, outlength;
    char name, direction;    
    int throwcount;
    int movementpoints;
    bool reachedFlag, inmaze, instartingarea;
    bool foodpoisoned, disoriented, triggered;
} Player;

typedef struct 
{
    int startfloor;
    int startwidth;
    int startlength;
    int endfloor;
    int endwidth;
    int endlength;
} stair;

typedef struct 
{
    int startfloor;
    int width;
    int length;
    int endfloor;
} pole;

typedef struct 
{
    int floor;
    int startwidth;
    int startlength;
    int endwidth;
    int endlength;
} wall;

typedef struct {
    int floor;
    int width;
    int length;
} Flag;

// Global variables declarations
cell block[TOTALCELLS];
Player player[PLAYERS];
stair *stairs;
int numofstairs;
pole *poles;
int numofpoles;
wall *walls;
int numofwalls;
Flag flag;
unsigned int seed;
int currentRound = 0;
bool gameWon = false;
char winner = '\0';
FILE *logfile = NULL;

#endif