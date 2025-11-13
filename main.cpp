#include "RubiksCube.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

void printHelp() {
    std::cout << "\n=== RUBIK'S CUBE GAME ===\n";
    std::cout << "\nCommands:\n";
    std::cout << "  U   - Rotate Up face clockwise\n";
    std::cout << "  U'  - Rotate Up face counter-clockwise\n";
    std::cout << "  D   - Rotate Down face clockwise\n";
    std::cout << "  D'  - Rotate Down face counter-clockwise\n";
    std::cout << "  L   - Rotate Left face clockwise\n";
    std::cout << "  L'  - Rotate Left face counter-clockwise\n";
    std::cout << "  R   - Rotate Right face clockwise\n";
    std::cout << "  R'  - Rotate Right face counter-clockwise\n";
    std::cout << "  F   - Rotate Front face clockwise\n";
    std::cout << "  F'  - Rotate Front face counter-clockwise\n";
    std::cout << "  B   - Rotate Back face clockwise\n";
    std::cout << "  B'  - Rotate Back face counter-clockwise\n";
    std::cout << "\nOther Commands:\n";
    std::cout << "  shuffle - Shuffle the cube\n";
    std::cout << "  reset   - Reset to solved state\n";
    std::cout << "  history - Show move history\n";
    std::cout << "  help    - Show this help\n";
    std::cout << "  quit    - Exit the game\n";
    std::cout << "\nColor Key:\n";
    std::cout << "  W = White   Y = Yellow\n";
    std::cout << "  R = Red     O = Orange\n";
    std::cout << "  G = Green   B = Blue\n";
}

void printWelcome() {
    std::cout << "\n";
    std::cout << "????????????????????????????????????????\n";
    std::cout << "?   WELCOME TO RUBIK'S CUBE GAME!     ?\n";
    std::cout << "????????????????????????????????????????\n";
    std::cout << "\nSolve the cube by making all faces a single color!\n";
    std::cout << "Type 'help' for commands.\n";
}

std::string toUpperCase(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return str;
}

int main() {
    RubiksCube cube;
    std::string input;
    bool running = true;
    
    printWelcome();
    printHelp();
    
    // Shuffle the cube at start
    cube.shuffle(20);
    cube.display();
    
    while (running) {
        std::cout << "\nEnter move (or 'help'): ";
        std::getline(std::cin, input);
        
        // Trim whitespace
        size_t start = input.find_first_not_of(" \t");
        size_t end = input.find_last_not_of(" \t");
        if (start != std::string::npos && end != std::string::npos) {
            input = input.substr(start, end - start + 1);
        }
        
        if (input.empty()) {
            continue;
        }
        
        std::string upperInput = toUpperCase(input);
        
        if (upperInput == "QUIT" || upperInput == "EXIT" || upperInput == "Q") {
            std::cout << "Thanks for playing! Final move count: " << cube.getMoveCount() << "\n";
            running = false;
        }
        else if (upperInput == "HELP" || upperInput == "H") {
            printHelp();
        }
        else if (upperInput == "SHUFFLE") {
            int moves;
            std::cout << "How many moves? (default 20): ";
            std::string numInput;
            std::getline(std::cin, numInput);
            if (numInput.empty()) {
                moves = 20;
            } else {
                moves = std::atoi(numInput.c_str());
                if (moves <= 0) moves = 20;
            }
            cube.shuffle(moves);
            cube.display();
        }
        else if (upperInput == "RESET") {
            cube.reset();
            std::cout << "Cube reset to solved state!\n";
            cube.display();
        }
        else if (upperInput == "HISTORY") {
            cube.showMoveHistory();
        }
        else {
            // Try to process as a move
            cube.processMove(input);
            cube.display();
            
            if (cube.isSolved()) {
                std::cout << "\n";
                std::cout << "????????????????????????????????????????\n";
                std::cout << "?    CONGRATULATIONS! YOU WON!        ?\n";
                std::cout << "????????????????????????????????????????\n";
                std::cout << "\nYou solved the cube in " << cube.getMoveCount() << " moves!\n";
                
                std::cout << "\nPlay again? (y/n): ";
                std::string playAgain;
                std::getline(std::cin, playAgain);
                if (!playAgain.empty() && (playAgain[0] == 'y' || playAgain[0] == 'Y')) {
                    cube.shuffle(20);
                    cube.display();
                } else {
                    running = false;
                }
            }
        }
    }
    
    return 0;
}
