#pragma once // prevents multiple calls/inclusions of a headerfile
#include <String>
using namespace std;

struct wall{ // our wall data type decalred that holds the attributes of the wall
	int Wall_x;
	int wall_gap;
	int wall_gap_start; 
	int wall_gap_end;
	bool passed;
	};

// all the protoypes of the functions, to communicate betwwen both main.cpp and myfunction.cpp
void title();
void printcenter(string, int);
void scoring(wall walls[3], int, int&);
void spacescreen(char screen[35][113]);
void printheader(int, int);
void printfooter(int, float);
void printscreen(char screen[35][113]);
void setwalls(wall walls[3]);
void drawbird(int, int, char screen[35][113]);
void drawwalls(wall walls[3], char screen[35][113]);
void resetwall(wall walls[3], int);
void update(float, float&, float&, wall walls[3]);
void drawscreen(wall walls[3], int, int, char screen[35][113]);
bool collision(int, int, wall walls[3]);
void typein(const string&, int delayms);
bool loadbestscore(int&);
bool savebestscore(int);