#include <iostream> // Program beings
#include <conio.h>
#include <windows.h>
#include "myfunctions.h"
#include <cmath>
#include <string>

using namespace std;

float gravity = 0.240;

int main() // Main function beings
{
	HANDLE mycursor = GetStdHandle(STD_OUTPUT_HANDLE); // setting up cursor
	
	HWND consoleWindow = GetConsoleWindow(); // maximizing the terminal
	ShowWindow(consoleWindow, SW_MAXIMIZE);
	
	bool isrunning = false, story = false, instructions = false, istrying = false; // using flags to know which part to iterate/execute instead of nesting everything, helps with complexity
	
	COORD coordinates = {0, 0}; // setting up the default coords for the cursor to return to
	
	int height = 30, width = 113; // setting up the screen's grid array
    char screen[30][113];
    
	
	int bird_x = 8; // declaring and intializing the the variables related to the bird
	float bird_y = 14.0;
	float bvelocity_y = 0.0;
	
	int speed = 1, score = 0, bestscore = 0; // more initializing for future use
	
	loadbestscore(bestscore); // loads the best score that we have till now, from the binary file
	
	wall walls[3]; // using wall variable (decalred throught struct in headerfile) to declare an array for 3 walls, obstacles
	
	float fps = 0.0; // will store the live fps
	DWORD start = 0, elapsed = 0; // using built-in window.h's datatype to declare two varriables which will be used in future to calculate fps
	CONSOLE_CURSOR_INFO cursor; // create an object for cursor's info
	
	GetConsoleCursorInfo(mycursor, &cursor); // gets the current configration/info of cursor

	cursor.bVisible = FALSE; // sets the visibility of the cursor to false

	SetConsoleCursorInfo(mycursor, &cursor); // sets the current configration/info of cursor
	
	CONSOLE_FONT_INFOEX font = {}; // setting up the text size for improved zoom/aspect ratio
	
	font.cbSize = sizeof(font); // initialize struct size for Windows API

	GetCurrentConsoleFontEx(mycursor, FALSE, &font); // gets info

	font.dwFontSize.Y = 27; // setting up size for y axis, automatically adjusts x as the text is not stretchable

	SetCurrentConsoleFontEx(mycursor, FALSE, &font); // updates info
	
	char key = 0; // initialization to zero
	
	do // the program's whole systematic loop begins here
	{
		system("cls"); // we print menu
  		system("color EC");
		cout << string(width, '=') << "\n";
        cout << string(width, '=') << "\n\n";
        title(); // prints the flappy bird in ASCII character format
		cout << "\n\n";
        cout << string(width, '-') << "\n\n";
        printcenter("Welcome To The Game", width); // a function being called that centers the string
        printcenter("Enjoy The Game Made By Saif and Ahsan\n", width);
        cout << string(width, '-') << "\n\n";

        printcenter("Enter: to Start\n", width); // give choices
        printcenter("1: Game's Story\n", width);
        printcenter("2: Intruction\n", width);
        printcenter("ESC: to Quit\n\n", width);

        cout << string(width, '-') << "\n\n";
        printcenter("SELECT THE OPTION TO CONTINUE\n", width);
        cout << string(width, '=') << "\n";
		cout << string(width, '=') << "\n";
        do // validation loop begins
        {
  		    key = _getch();
		}
	 	while(key != 13 && key != '1' && key != '2' && key != 27); // validates if the user enters the allowed keys

        switch (key) { // switch statement to figure out next action, by flaging in each case (flagging only one block of code)
            case 13:
                isrunning = true;
                istrying = true;
                break;
            case '1':
                story = true;
				break;
            case '2':
                instructions = true;
                break;
            case 27:
                cout << "\nExiting game. Goodbye!\n";
                break;
            default:
            	cout << "EXITED";
                break;
        }

		system("cls");
	
		if(isrunning) // Intializes and Resets game state for future tries
		{
  		    system("color F0");

    		score = 0;
    		bird_y = 14;
    		bvelocity_y = 0.0;
    		speed = 1;
    		fps = 0;

    		spacescreen(screen); // A fuction that fills an array with spaces
    		setwalls(walls); // A function that sets the initial values for the game-loop/each run

    		drawscreen(walls, bird_x, lround(bird_y), screen); // draws the objects at their apporpriate coordinates

    		printheader(score, bestscore); // prints the header of the total display
    		printscreen(screen); // prints the array/game console-display of the total display
    		printfooter(speed, fps); // prints the footer of the total display
		}
	
		while (istrying) // a loop that checks if the user want to keep trying
		{
  		    _getch(); 
	
			while(isrunning) // Game-Loop begins here
			{
			    elapsed = GetTickCount() - start; // Calculate FPS

				if (elapsed > 0)
 				    fps = 1000.0 / elapsed;

				start = GetTickCount(); // gets the current run-time of the cpu and assigns it to the start variable

	
	        	if(_kbhit()) // Checking if the Key is available
				{
	   			    char tkey = _getch();
	 	
 	    			switch(tkey)
   					{
   		 			    case 32: {
						    bvelocity_y = -1.42; // decrement in the velocity to jump
  	 		    			break;
						    }
  						case 27: {
		 				    isrunning = false; // code to exit the game loop
  							istrying = false;
	 		    			break;
	  	    				}
   					}
	     	
   				}
	 
		    	spacescreen(screen); // Wiping the arry clean
  	
				update(gravity, bvelocity_y, bird_y, walls); // Updates the velocity and the position of each wall
	
				scoring(walls, bird_x, score); // increments the score under true conditions
	
				if(collision(bird_x, lround(bird_y), walls)) // checks for the collision
			    {
			 	    isrunning = false;
			    }
	
				drawscreen(walls, bird_x, lround(bird_y), screen); // then draws the updated array to the array
	
				SetConsoleCursorPosition(mycursor, coordinates); // sets the cursor to the intial cordinated, set at the begining to print the whole frame, used to avoid flickering

				printheader(score, bestscore); // prints the header of the total display
	
				printscreen(screen); // prints the array/game console-display of the total display
	
				printfooter(speed, fps); // prints the footer of the total display

				cout << flush; // flushes the whole frame

				Sleep(44); // puts the execution to stop for sometime, used to control the extremely high speed
	
            }
            
            // colision message's logical setup
 			if(istrying) 
 			{
 			    Sleep(400);
				if (score > bestscore)
				{
	    		    bestscore = score; // evaluate if the new score is the best
	    			savebestscore(bestscore); // wrties the bestscore to the binary file
				}
		    
 				system("cls");
 				system("color CF");
 				cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
 				printcenter("================================", 129);
 				printcenter("Collision Detected \n", 133);
 				printcenter("Press Enter to try again", 133);
 				printcenter("================================", 129);
				char tkey;

				do // validate further input
				{
 	    		    tkey = _getch();
				}
				while (tkey != 13 && tkey != 27);
	
				switch(tkey) // restarting the game-loop
				{
 	    		    case 13: {
 		    		    isrunning = true;
	      				system("cls");
   		  				system("color F0");
   		  				score = 0;
   		  				spacescreen(screen);
	      				setwalls(walls);
   						bird_y = 14;
	   	 				bvelocity_y = 0.0;
   						drawscreen(walls, bird_x, lround(bird_y), screen);
   						printheader(score, bestscore);
						printscreen(screen);
						printfooter(speed, fps);	  		  
  						break;
		  				}
    				case 27: // breaking past the "istrying" loop
   				 	    istrying = false;
    	 				break;

				}
	        }
	    }

 		if(story) // prints the story-menu to the user
 		{
   		    cout << string(width, '=') << "\n";
  			cout << string(width, '=') << "\n\n";
 			title(); 
			cout << "\n\n";
        	cout << string(width, '-') << "\n\n";
			printcenter("Enjoy The Game Made By Saif and Ahsan\n", width);
        	cout << string(width, '-') << "\n\n";
			typein("Flappy Bird doesnt have a traditional ingame story its story is really", 35);
        	typein("the tale of its creation, sudden viral explosion, and dramatic removal", 35);
        	typein("by its developer, Dong Nguyen. The game itself is intentionally simple:", 35);
        	typein(" you guide a small bird named Faby through pipes with no lore,", 35);
        	typein("characters, or plot. The real narrative lives outside the game\n", 35);
        
        	printcenter("ESC: to go back\n\n", width);

        
        	cout << string(width, '=') << "\n";
			cout << string(width, '=') << "\n";
				 	
        	char tkey;
        	do // validation
			{
 	 		    tkey = _getch();
			}
			while(tkey != 27);
            story = false;
	    }
	
		if(instructions) // prints the instruction-menu to the user
		{
  		    cout << string(width, '=') << "\n";
        	cout << string(width, '=') << "\n\n";
        	title(); 
			cout << "\n\n";
        	cout << string(width, '-') << "\n\n";
        	printcenter("Welcome To The Game", width);
        	printcenter("Enjoy The Game Made By Saif and Ahsan\n", width);
        	cout << string(width, '-') << "\n\n";

        	printcenter("1. Press Space to Jump\n", width);
        	printcenter("2. Must not touch any wall or boundry\n", width);
        	printcenter("3. Dodge through the space between obstacles\n", width);
        	printcenter("4. 1x Point is granted (only) when you pass the obstacle\n", width);
        	printcenter("ESC: to go back\n\n", width);

        
        	cout << string(width, '=') << "\n";
			cout << string(width, '=') << "\n";
        	char tkey;
        
        	do // validation
        	{
   			    tkey = _getch();
			}
			while(tkey != 27);
            instructions = false;
		}
	}
	while (key != 27); // condition to check if the user left the program at the menu or not
	
	system("cls");
	cout << "EXITED";
} // Main function Ends

// Programs End
	