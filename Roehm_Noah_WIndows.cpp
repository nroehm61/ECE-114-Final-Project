#include <iostream>
#include <string.h>
#include <vector>
#include <random>
#include <cstdlib>
#define BOMBS 6
#define ATTEMPS 15
#define ROWS 7
#define COLUMNS 7

int main(int argc, char const *argv[])
{
    // Variables
    char gridClean[ROWS][COLUMNS] = // Game board that will be altered after each guess
        {
            {'-', '-', '-', '-', '-', '-', '-'},
            {'-', '-', '-', '-', '-', '-', '-'},
            {'-', '-', '-', '-', '-', '-', '-'},
            {'-', '-', '-', '-', '-', '-', '-'},
            {'-', '-', '-', '-', '-', '-', '-'},
            {'-', '-', '-', '-', '-', '-', '-'},
            {'-', '-', '-', '-', '-', '-', '-'},
        };
    char gridHidden[ROWS][COLUMNS] = // Hidden game board that has bombs and jerry
        {
            {'o', 'o', 'o', 'o', 'o', 'o', 'o'},
            {'o', 'o', 'o', 'o', 'o', 'o', 'o'},
            {'o', 'o', 'o', 'o', 'o', 'o', 'o'},
            {'o', 'o', 'o', 'o', 'o', 'o', 'o'},
            {'o', 'o', 'o', 'o', 'o', 'o', 'o'},
            {'o', 'o', 'o', 'o', 'o', 'o', 'o'},
            {'o', 'o', 'o', 'o', 'o', 'o', 'o'},
        };
    int bombs = 0;
    int attemp = 0;
    int row, col;        // Where viilain puts bombs
    std::string villain; // Villain's name
    std::string agent;   // Agent's name
    std::string city;    // Agent's residency
    bool jerry = false;  // has jerry been found
    char cont;

    system("cls"); // clear the board

    // Intro
    std::cout << "Welcome players!\n"
              << "One of you shall be the Villain\n"
              << "and the other the Special Agent\n";

    // Ask for Villian's Name
    std::cout << "\nVillain, what is your villain name? ";
    std::getline(std::cin, villain);
    std::cout << std::endl;

    // Ask for Agent's Name and Hometown
    std::cout << "Agent, what is your code name? ";
    std::getline(std::cin, agent);
    std::cout << "Agent " << agent << ", where do you live? ";
    std::getline(std::cin, city);
    std::cout << std::endl;

    // Villain's role
    std::cout << villain << ", You have been tasked with destroying " << city << ".\n"
              << "We have prepared " << BOMBS << " for you to hide across " << city << ".\n"
              << "If you can succed with this task you will be allowed join us\n"
              << "           - The Organization\n"
              << std::endl;

    // Agent's Role
    std::cout << "Agent " << agent << ", we have been tipped off that there have are\n"
              << BOMBS << " bombs planted in " << city << ". Your mission is to find\n"
              << "all " << BOMBS << " before they go off. We have gotten you access to\n"
              << "the electrical control panel of " << city << " to cut the power\n"
              << "to where the bombs are. There is only enough time to cut " << ATTEMPS << "\n"
              << "wires. But be careful, The Organization's right hand man, Jerry,\n"
              << "will try to sabotage and stop you. Good luck Agent.\n"
              << std::endl;

    // Villians Screen
    // Ask where bombs go
    std::cout << "Ok " << villain << ", where would you like to put the bombs?\n"
              << std::endl;

    // Print board
    std::cout << "# 1 2 3 4 5 6 7\n";
    for (int i = 0; i < ROWS; i++)
    {
        std::cout << i + 1 << " ";
        for (int j = 0; j < COLUMNS; j++)
        {
            std::cout << gridClean[i][j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;

    // Place bombs
    while (bombs < BOMBS)
    {
        std::cout << "Bomb #" << bombs + 1 << ":\n";
        std::cout << "Row: ";
        while (true)
        {
            while (!(std::cin >> row) || row < 1 || row > ROWS) // Row
            {
                std::cout << "Wrong input! Enter row again: ";
                std::cin.clear();
                while (std::cin.get() != '\n')
                {
                }
            }
            std::cout << "Column: ";
            while (!(std::cin >> col) || col < 1 || col > COLUMNS) // Column
            {
                std::cout << "Wrong input! Enter column again: ";
                std::cin.clear();
                while (std::cin.get() != '\n')
                {
                }
            }

            if (gridHidden[row - 1][col - 1] == '!')
            {
                std::cout << "There is already a bomb here. Please choose another location\n";
            }
            else
            {
                gridHidden[row - 1][col - 1] = '!';
                bombs++;
                break;
            }
        }
    }

    // Place Jerry
    srand((unsigned)time(NULL));
    do
    {
        row = rand() % ROWS;
        col = rand() % COLUMNS;

    } while (gridHidden[row][col] == '!');
    gridHidden[row][col] = 'j';

    // Reset board
    system("cls"); // for windows
    bombs = 0;     // reset bomb count

    // Agent's Screen
    do
    {
        attemp += 1;
        std::cout << "Attemp #" << attemp << ':' << std::endl;

        // Print board
        std::cout << "# 1 2 3 4 5 6 7\n";
        for (int i = 0; i < ROWS; i++)
        {
            std::cout << i + 1 << " ";
            for (int j = 0; j < COLUMNS; j++)
            {
                std::cout << gridClean[i][j] << " ";
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;

        std::cout << " - = uncut wire\n"
                  << " o = cut wire\n"
                  << " ! = found bomb\n"
                  << std::endl;

        std::cout << "You have found " << bombs << " of " << BOMBS << " bomb(s).\n";
        std::cout << "Which wire would you like to cut next?:\n";
        while (true)
        {
            std::cout << "Row: ";
            while (!(std::cin >> row) || row < 1 || row > ROWS) // Row
            {
                std::cout << "Wrong input! Enter row again: ";
                std::cin.clear();
                while (std::cin.get() != '\n')
                {
                }
            }
            std::cout << "Column: ";
            while (!(std::cin >> col) || col < 1 || col > COLUMNS) // Column
            {
                std::cout << "Wrong input! Enter column again: ";
                std::cin.clear();
                while (std::cin.get() != '\n')
                {
                }
            }

            if (gridClean[row - 1][col - 1] == '!')
            {
                std::cout << "There is already a bomb here. Please choose another location:\n";
            }
            else
                break;
        }

        if (gridHidden[row - 1][col - 1] == 'j') // If jerry is found
            jerry = true;

        if (gridHidden[row - 1][col - 1] == '!') // If a bomb is found
        {
            bombs++;
            std::cout << "\nYou found a bomb at (" << row << ", " << col << ")\n";
        }

        if (gridHidden[row - 1][col - 1] == 'o') // If nothing is found
        {
            std::cout << "\nThere was not a bomb at (" << row << ", " << col << ")\n";
        }

        gridClean[row - 1][col - 1] = gridHidden[row - 1][col - 1]; // Update game board

        std::cout << ATTEMPS - attemp << " cuts remain\n"
                  << std::endl;

        std::cout << "Would you like to give up? (y or n) ";
        while (!(std::cin >> cont) || (cont != 'y' && cont != 'n')) // Asking if want to continue and acting as a time stopper
        {
            std::cout << "Wrong input! please try again: ";
            std::cin.clear();
            while (std::cin.get() != '\n')
            {
            }
        }

        if (cont == 'y')
            break;

        system("cls"); // Clear terminal for windows

    } while (!(jerry) && attemp < ATTEMPS && bombs < BOMBS);

    // Result
    if (jerry) // If jerry is found
    {
        std::cout << "()-().----.              .\n"
                  << " \\\"/` ___  ;___    _____.'\n"
                  << "  ` ^^   ^^\n"
                  << std::endl; // ASCII art by Joan Stark

        std::cout << "OH NO!!! You cut Jerry's tail. He has stolen your tools, and now there is no way to stop the...\n"
                  << std::endl;

        std::cout << "          _ ._  _ , _ ._\n"
                  << "        (_ ' ( `  )_  .__)\n"
                  << "      ( (  (    )   `)  ) _)\n"
                  << "     (__ (_   (_ . _) _) ,__)\n"
                  << "         `~~`\\ ' . /`~~`\n"
                  << "              ;   ;\n"
                  << "              /   \\\n"
                  << "_____________/_ __ \\_____________\n"
                  << std::endl;

        std::cout << villain << ". Great Job but you succeed this time thanks Jerry.\n"
                  << "We will contact you about you about your next assignment.\n"
                  << "           - The Organization\n"
                  << std::endl;
    }
    else if (bombs == BOMBS) // If all the bombs are found
    {
        std::cout << "Congradulations Agent " << agent << "!\n"
                  << "You have found all the bombs and have saved " << city
                  << "!\n"
                  << std::endl;

        std::cout << "It took you " << attemp << " cuts to find all the bombs"
                  << std::endl;

        // Print board
        std::cout << "# 1 2 3 4 5 6 7\n";
        for (int i = 0; i < ROWS; i++)
        {
            std::cout << i + 1 << " ";
            for (int j = 0; j < COLUMNS; j++)
            {
                std::cout << gridClean[i][j] << " ";
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;

        std::cout << " - = uncut wire\n"
                  << " o = cut wire\n"
                  << " ! = found bomb\n"
                  << std::endl;

        std::cout << villain << ". You have failed to blow up " << city << ".\n"
                  << "You will not be accepted in to The Organization.\n"
                  << "Your failer will not be forgotten.\n"
                  << "           - The Organization\n"
                  << std::endl;
    }
    else if (attemp == ATTEMPS) // If not all bombs are found in time
    {
        std::cout << "Agent " << agent << ", I am sorry but you have failed to find all the bombs.\n"
                  << "Thank you for your service.\n"
                  << std::endl;

        std::cout << "          _ ._  _ , _ ._\n"
                  << "        (_ ' ( `  )_  .__)\n"
                  << "      ( (  (    )   `)  ) _)\n"
                  << "     (__ (_   (_ . _) _) ,__)\n"
                  << "         `~~`\\ ' . /`~~`\n"
                  << "              ;   ;\n"
                  << "              /   \\\n"
                  << "_____________/_ __ \\_____________\n"
                  << std::endl;

        std::cout << "Congradulations " << villain << ". You have successful blown up " << city << ".\n"
                  << "You will be hearing from us soon. Welcome to The Organization.\n"
                  << "           - The Organization\n"
                  << std::endl;
    }
    else if (cont == 'y') // If agent oppted to give up
    {
        std::cout << "\nYou have disapointed this agency Agent " << agent << ".\n"
                  << "Good day.\n"
                  << std::endl;

        std::cout << "          _ ._  _ , _ ._\n"
                  << "        (_ ' ( `  )_  .__)\n"
                  << "      ( (  (    )   `)  ) _)\n"
                  << "     (__ (_   (_ . _) _) ,__)\n"
                  << "         `~~`\\ ' . /`~~`\n"
                  << "              ;   ;\n"
                  << "              /   \\\n"
                  << "_____________/_ __ \\_____________\n"
                  << std::endl;

        std::cout << "Great job " << villain << ". You have successful blown up " << city << "\n"
                  << "by getting the agent to give up. You will be hearing\n"
                  << "from us soon. Welcome to The Organization.\n"
                  << "           - The Leader\n"
                  << std::endl;
    }
    else // Check to make sure everything works right
    {
        std::cout << "Error! Something went wrong." << std::endl;
    }

    // Thanks for playing
    std::cout << "Thanks for playing" << std::endl;

    return 0;
}
