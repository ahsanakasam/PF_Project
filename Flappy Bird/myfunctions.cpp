#include "myfunctions.h"
#include <iostream>
#include <conio.h>
#include <random>
#include <iomanip>
#include <string>
#include <windows.h>
#include <fstream>
#include <cstdint>
#include <cstdio>

using namespace std;

int height = 30, width = 113, thickness = 5; // intializing some varriables that are going to be used alot

random_device seed; // using random engine to generate the random int values for random obstacle-attributes
mt19937 g(seed());
uniform_int_distribution<int> range(4, 20);

void spacescreen(char screen[30][113]) // Function to clear the screen-array-grid
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
            screen[i][j] = ' ';
    }
}

void printscreen(char screen[30][113]) // Function to print on the screen
{					  
 	for (int i = 0; i < height; i++)
    {
    	cout << ("|| ");
    	cout.write(screen[i], width);
    	cout << ("||");
 		cout << "\n";
	}
}

void printheader(int score, int bestscore) // prints the header of the total display
{
	cout << "  " << string(width, '=') << "\n  ";
    cout << setw(50) << left << "ESC: to exit";
    cout << setw(28) << left << ("Score: " + to_string(score));
    cout << setw(34) << right << ("Best: " + to_string(bestscore)) << "\n  ";
    cout << string(width, '=') << "\n  " << string(width, '=') << "\n";
}

void printfooter(int speed, float fps) // prints the footer of the total display
{
	cout << "  " << string(width, '=') << "\n  " << string(width, '=') << "\n  ";
    cout << setw(48) << left << "SPACE: to jump";
    cout << setw(28) << left << ("Speed: " + to_string(speed));
    cout << setw(35) << right << ("FPS: " + to_string(lround(fps))) << "\n  ";
    cout << string(width, '=') << "\n";
}


void drawbird(int bird_x, int bird_y, char screen[30][113]) // Function to draw a bird in the array
{
	if (bird_y < 0)
        bird_y = 0;
    else if (bird_y >= height)
        bird_y = height - 1;
	
	screen[bird_y][bird_x] = '*';
	screen[bird_y][bird_x+1] = '_';
	screen[bird_y][bird_x+2] = '*';
	 
}

void drawwalls(wall walls[3], char screen[30][113]) // Function to draw the walls int the array
{

	for (int w = 0; w < 3; w++) // to loop the elements of the array
	{
		if (walls[w].Wall_x + thickness > 0 && walls[w].Wall_x < width) // to skip the drawing of walls which are fully outside the screen
  		{	    
			//for the uper part of the wall
	    	for (int i = 0; i < walls[w].wall_gap_start; i++) // for y-axis (rows)
    		{
			    for (int j = walls[w].Wall_x; j < walls[w].Wall_x + thickness; j++) // for x-axis (column)
            		if (j >= 0 && j < width) // to check if any wall is partially outside the screen and to prevent the outside part from being drawn into the array
	   	  			    screen[i][j] = '#'; // Actual drawing
			}
    		// for the lower part of the wall
    		   
       		for (int i = walls[w].wall_gap_end; i < height; i++) // for y-axis (rows)
       		{
				for (int j = walls[w].Wall_x; j < walls[w].Wall_x + thickness; j++) // for x-axis (column)
	   				if (j >= 0 && j < width) // to check if any wall is partially outside the screen and to prevent the outside part from being drawn into the array
            		    screen[i][j] = '#'; // Actual drawing
			}
		}
	}
}

void setwalls(wall walls[3])  // function to setup intital values of all the walls
{	
	int x_iterative = 50;
	
	for (int w = 0; w < 3; w++)
	{
	 	walls[w].wall_gap = 6;
	  	walls[w].passed = false;
	
		int num = range(g);
	
		walls[w].wall_gap_start = num;
		
		if (w == 0)
		   walls[w].Wall_x = x_iterative;
		  
		else if (walls[w].wall_gap_start < 8 || walls[w].wall_gap_start > 16)
  		    walls[w].Wall_x = x_iterative += 45;
						
		else
			walls[w].Wall_x = x_iterative += 36;
							  
	    walls[w].wall_gap_end = walls[w].wall_gap_start + walls[w].wall_gap;
	}
}

void resetwall(wall walls[3], int wallno) // Function to reset the exceeding wall
{
	int greatest = walls[0].Wall_x;
	
	for (int w = 0; w < 3; w++)
	{
		if (walls[w].Wall_x > greatest)
		   greatest = walls[w].Wall_x;
    }
	
	int num = range(g);
	
	walls[wallno].wall_gap_start = num;
								
	if (walls[wallno].wall_gap_start < 8 || walls[wallno].wall_gap_start > 16)
	    walls[wallno].Wall_x = greatest + 45;
						
	else
		walls[wallno].Wall_x = greatest + 36;
	
	walls[wallno].wall_gap_end = walls[wallno].wall_gap_start + walls[wallno].wall_gap;
	walls[wallno].passed = false;	
  }


void update(float gravity, float& bvelocity_y, float& bird_y, wall walls[3]) // Function to update the bird's y-axis, x-axis of wall and then draw them
{
    if (bvelocity_y < 1.8) // changes the position
	bvelocity_y += gravity; // velocity is updated
	else
    bvelocity_y += gravity * 0.20; // velocity is updated
	
	bird_y += bvelocity_y;
	
	for (int w = 0; w < 3; w++) // Position of the wall is updated
		walls[w].Wall_x--;
						  
    for (int w = 0; w < 3; w++) // if the position reaches negative screen-index it should be reset
	{
		if(walls[w].Wall_x + thickness <= 0)
		    resetwall(walls, w);	 
	}
}

void drawscreen(wall walls[3], int bird_x, int bird_y, char screen[30][113])
{
	drawbird(bird_x, bird_y, screen); // draws bird to new cordinates
	drawwalls(walls, screen); // draws wall to the new coordinates
}

bool collision(int bird_x, int bird_y, wall walls[3]) // checks for the collision against border or the wall
{
	if (bird_y < 0 || bird_y >= height)
	{
	 	return true;
	}
	
	for (int w = 0; w < 3; w++)
	{
	 	if (!(bird_x + 2 < walls[w].Wall_x || bird_x >= walls[w].Wall_x + thickness))
		{
			if(!(bird_y >= walls[w].wall_gap_start && bird_y < walls[w].wall_gap_end))
			    return true;
		}
	}
	return false;
	
}


void scoring(wall walls[3], int bird_x, int& score) // increments the score under true conditions
{
	for (int w = 0; w < 3; w++)
	{
		if (bird_x >= walls[w].Wall_x + thickness)
  		{
	   	    if (walls[w].passed == false)
 			{
  		        score++;
  			    walls[w].passed = true;
		    }
		}
	}
}

void printcenter(string text, int width) // a function that centers the string
{
    int length = text.length();

    if (length < width)
    {
        int padding = (width - length) / 2;

        cout << string(padding, ' ');
    }

    cout << text << '\n';
}

void title() // a function that holds the title and prints it when required
{
	string label[] = {
R"(  ______ _                           ____  _         _ )",
R"( |  ____| |                         |  _ \(_)       | |)",
R"( | |__  | | __ _ _ __  _ __  _   _  | |_) |_ _ __ __| |)",
R"( |  __| | |/ _` | '_ \| '_ \| | | | |  _ <| | '__/ _` |)",
R"( | |    | | (_| | |_) | |_) | |_| | | |_) | | | | (_| |)",
R"( |_|    |_|\__,_| .__/| .__/ \__, | |____/|_|_|  \__,_|)",
R"(                | |   | |     __/ |                    )",
R"(                |_|   |_|    |___/                     )"};

for (int i = 0; i < 8; i++)
	printcenter(label[i], width);
}


void typein(const string& text, int delayms) // a function that types text slowly, each character one by one, while being centered
 {
 	int length = text.length();

    if (length < width)
    {
        int padding = (width - length) / 2;

        cout << string(padding, ' ');
    }
    
    for (char c : text) 
	{
        cout << c << flush;
        Sleep(delayms);   // delay
	}
	cout << '\n';
}

bool loadbestscore(int& bestscore) // loads the best score, from the binary file
{
    ifstream file("highscore.dat", ios::binary);

    if (!file)
    {
        bestscore = 0;
        return true;
    }

    uint32_t score = 0;

    file.read(
        reinterpret_cast<char*>(&score),
        sizeof(score)
    );

    if (!file || file.peek() != EOF)
    {
        file.close();
        return false;
    }

    bestscore = static_cast<int>(score);

    file.close();

    return true;
}

bool savebestscore(int bestscore) // wrties the bestscore to the binary file
{
    ofstream file("highscore.dat", ios::binary);

    if (!file)
        return false;

    uint32_t score = bestscore;

    file.write(
        reinterpret_cast<const char*>(&score),
        sizeof(score)
    );

    file.close();

	return !file.fail();
}

