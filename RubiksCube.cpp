#include "RubiksCube.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>

RubiksCube::RubiksCube() : moveCount(0) {
    reset();
}

void RubiksCube::reset() {
    // Initialize each face with its color
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            faces[0][i][j] = Color::WHITE;   // UP
            faces[1][i][j] = Color::YELLOW;  // DOWN
            faces[2][i][j] = Color::BLUE;    // LEFT
            faces[3][i][j] = Color::GREEN;   // RIGHT
            faces[4][i][j] = Color::RED;     // FRONT
            faces[5][i][j] = Color::ORANGE;  // BACK
        }
    }
    moveCount = 0;
    moveHistory.clear();
}

void RubiksCube::rotateFaceClockwise(Face face) {
    int f = static_cast<int>(face);
    Color temp[3][3];
    
    // Copy the face
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            temp[i][j] = faces[f][i][j];
        }
    }
    
    // Rotate 90 degrees clockwise
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            faces[f][i][j] = temp[2 - j][i];
        }
    }
}

void RubiksCube::rotateFaceCounterClockwise(Face face) {
    int f = static_cast<int>(face);
    Color temp[3][3];
    
    // Copy the face
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            temp[i][j] = faces[f][i][j];
        }
    }
    
    // Rotate 90 degrees counter-clockwise
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            faces[f][i][j] = temp[j][2 - i];
        }
    }
}

void RubiksCube::rotateU(bool clockwise) {
    if (clockwise) {
        rotateFaceClockwise(Face::UP);
        moveHistory.push_back("U");
    } else {
        rotateFaceCounterClockwise(Face::UP);
        moveHistory.push_back("U'");
    }
    
    // Rotate adjacent top rows
    Color temp[3];
    for (int i = 0; i < 3; ++i) temp[i] = faces[4][0][i]; // FRONT
    
    if (clockwise) {
        for (int i = 0; i < 3; ++i) faces[4][0][i] = faces[3][0][i]; // RIGHT -> FRONT
        for (int i = 0; i < 3; ++i) faces[3][0][i] = faces[5][0][i]; // BACK -> RIGHT
        for (int i = 0; i < 3; ++i) faces[5][0][i] = faces[2][0][i]; // LEFT -> BACK
        for (int i = 0; i < 3; ++i) faces[2][0][i] = temp[i];        // FRONT -> LEFT
    } else {
        for (int i = 0; i < 3; ++i) faces[4][0][i] = faces[2][0][i]; // LEFT -> FRONT
        for (int i = 0; i < 3; ++i) faces[2][0][i] = faces[5][0][i]; // BACK -> LEFT
        for (int i = 0; i < 3; ++i) faces[5][0][i] = faces[3][0][i]; // RIGHT -> BACK
        for (int i = 0; i < 3; ++i) faces[3][0][i] = temp[i];        // FRONT -> RIGHT
    }
    
    moveCount++;
}

void RubiksCube::rotateD(bool clockwise) {
    if (clockwise) {
        rotateFaceClockwise(Face::DOWN);
        moveHistory.push_back("D");
    } else {
        rotateFaceCounterClockwise(Face::DOWN);
        moveHistory.push_back("D'");
    }
    
    // Rotate adjacent bottom rows
    Color temp[3];
    for (int i = 0; i < 3; ++i) temp[i] = faces[4][2][i]; // FRONT
    
    if (clockwise) {
        for (int i = 0; i < 3; ++i) faces[4][2][i] = faces[2][2][i]; // LEFT -> FRONT
        for (int i = 0; i < 3; ++i) faces[2][2][i] = faces[5][2][i]; // BACK -> LEFT
        for (int i = 0; i < 3; ++i) faces[5][2][i] = faces[3][2][i]; // RIGHT -> BACK
        for (int i = 0; i < 3; ++i) faces[3][2][i] = temp[i];        // FRONT -> RIGHT
    } else {
        for (int i = 0; i < 3; ++i) faces[4][2][i] = faces[3][2][i]; // RIGHT -> FRONT
        for (int i = 0; i < 3; ++i) faces[3][2][i] = faces[5][2][i]; // BACK -> RIGHT
        for (int i = 0; i < 3; ++i) faces[5][2][i] = faces[2][2][i]; // LEFT -> BACK
        for (int i = 0; i < 3; ++i) faces[2][2][i] = temp[i];        // FRONT -> LEFT
    }
    
    moveCount++;
}

void RubiksCube::rotateL(bool clockwise) {
    if (clockwise) {
        rotateFaceClockwise(Face::LEFT);
        moveHistory.push_back("L");
    } else {
        rotateFaceCounterClockwise(Face::LEFT);
        moveHistory.push_back("L'");
    }
    
    // Rotate adjacent left columns
    Color temp[3];
    for (int i = 0; i < 3; ++i) temp[i] = faces[4][i][0]; // FRONT
    
    if (clockwise) {
        for (int i = 0; i < 3; ++i) faces[4][i][0] = faces[1][i][0]; // DOWN -> FRONT
        for (int i = 0; i < 3; ++i) faces[1][i][0] = faces[5][2-i][2]; // BACK -> DOWN
        for (int i = 0; i < 3; ++i) faces[5][2-i][2] = faces[0][i][0]; // UP -> BACK
        for (int i = 0; i < 3; ++i) faces[0][i][0] = temp[i];        // FRONT -> UP
    } else {
        for (int i = 0; i < 3; ++i) faces[4][i][0] = faces[0][i][0]; // UP -> FRONT
        for (int i = 0; i < 3; ++i) faces[0][i][0] = faces[5][2-i][2]; // BACK -> UP
        for (int i = 0; i < 3; ++i) faces[5][2-i][2] = faces[1][i][0]; // DOWN -> BACK
        for (int i = 0; i < 3; ++i) faces[1][i][0] = temp[i];        // FRONT -> DOWN
    }
    
    moveCount++;
}

void RubiksCube::rotateR(bool clockwise) {
    if (clockwise) {
        rotateFaceClockwise(Face::RIGHT);
        moveHistory.push_back("R");
    } else {
        rotateFaceCounterClockwise(Face::RIGHT);
        moveHistory.push_back("R'");
    }
    
    // Rotate adjacent right columns
    Color temp[3];
    for (int i = 0; i < 3; ++i) temp[i] = faces[4][i][2]; // FRONT
    
    if (clockwise) {
        for (int i = 0; i < 3; ++i) faces[4][i][2] = faces[0][i][2]; // UP -> FRONT
        for (int i = 0; i < 3; ++i) faces[0][i][2] = faces[5][2-i][0]; // BACK -> UP
        for (int i = 0; i < 3; ++i) faces[5][2-i][0] = faces[1][i][2]; // DOWN -> BACK
        for (int i = 0; i < 3; ++i) faces[1][i][2] = temp[i];        // FRONT -> DOWN
    } else {
        for (int i = 0; i < 3; ++i) faces[4][i][2] = faces[1][i][2]; // DOWN -> FRONT
        for (int i = 0; i < 3; ++i) faces[1][i][2] = faces[5][2-i][0]; // BACK -> DOWN
        for (int i = 0; i < 3; ++i) faces[5][2-i][0] = faces[0][i][2]; // UP -> BACK
        for (int i = 0; i < 3; ++i) faces[0][i][2] = temp[i];        // FRONT -> UP
    }
    
    moveCount++;
}

void RubiksCube::rotateF(bool clockwise) {
    if (clockwise) {
        rotateFaceClockwise(Face::FRONT);
        moveHistory.push_back("F");
    } else {
        rotateFaceCounterClockwise(Face::FRONT);
        moveHistory.push_back("F'");
    }
    
    // Rotate adjacent edges
    Color temp[3];
    for (int i = 0; i < 3; ++i) temp[i] = faces[0][2][i]; // UP bottom row
    
    if (clockwise) {
        for (int i = 0; i < 3; ++i) faces[0][2][i] = faces[2][2-i][2]; // LEFT -> UP
        for (int i = 0; i < 3; ++i) faces[2][i][2] = faces[1][0][i]; // DOWN -> LEFT
        for (int i = 0; i < 3; ++i) faces[1][0][i] = faces[3][2-i][0]; // RIGHT -> DOWN
        for (int i = 0; i < 3; ++i) faces[3][i][0] = temp[i];        // UP -> RIGHT
    } else {
        for (int i = 0; i < 3; ++i) faces[0][2][i] = faces[3][i][0]; // RIGHT -> UP
        for (int i = 0; i < 3; ++i) faces[3][i][0] = faces[1][0][2-i]; // DOWN -> RIGHT
        for (int i = 0; i < 3; ++i) faces[1][0][i] = faces[2][i][2]; // LEFT -> DOWN
        for (int i = 0; i < 3; ++i) faces[2][i][2] = temp[2-i];      // UP -> LEFT
    }
    
    moveCount++;
}

void RubiksCube::rotateB(bool clockwise) {
    if (clockwise) {
        rotateFaceClockwise(Face::BACK);
        moveHistory.push_back("B");
    } else {
        rotateFaceCounterClockwise(Face::BACK);
        moveHistory.push_back("B'");
    }
    
    // Rotate adjacent edges
    Color temp[3];
    for (int i = 0; i < 3; ++i) temp[i] = faces[0][0][i]; // UP top row
    
    if (clockwise) {
        for (int i = 0; i < 3; ++i) faces[0][0][i] = faces[3][i][2]; // RIGHT -> UP
        for (int i = 0; i < 3; ++i) faces[3][i][2] = faces[1][2][2-i]; // DOWN -> RIGHT
        for (int i = 0; i < 3; ++i) faces[1][2][i] = faces[2][i][0]; // LEFT -> DOWN
        for (int i = 0; i < 3; ++i) faces[2][i][0] = temp[2-i];      // UP -> LEFT
    } else {
        for (int i = 0; i < 3; ++i) faces[0][0][i] = faces[2][2-i][0]; // LEFT -> UP
        for (int i = 0; i < 3; ++i) faces[2][i][0] = faces[1][2][i]; // DOWN -> LEFT
        for (int i = 0; i < 3; ++i) faces[1][2][i] = faces[3][2-i][2]; // RIGHT -> DOWN
        for (int i = 0; i < 3; ++i) faces[3][i][2] = temp[i];        // UP -> RIGHT
    }
    
    moveCount++;
}

std::string RubiksCube::getColorChar(Color c) const {
    switch (c) {
        case Color::WHITE:  return "W";
        case Color::YELLOW: return "Y";
        case Color::RED:    return "R";
        case Color::ORANGE: return "O";
        case Color::GREEN:  return "G";
        case Color::BLUE:   return "B";
        default:            return " ";
    }
}

void RubiksCube::display() const {
    std::cout << "\n";
    
    // Display UP face
    std::cout << "      UP (White)\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << "      ";
        for (int j = 0; j < 3; ++j) {
            std::cout << getColorChar(faces[0][i][j]) << " ";
        }
        std::cout << "\n";
    }
    
    std::cout << "\n";
    
    // Display LEFT, FRONT, RIGHT, BACK faces side by side
    std::cout << "LEFT(B)  FRONT(R)  RIGHT(G)  BACK(O)\n";
    for (int i = 0; i < 3; ++i) {
        // LEFT
        for (int j = 0; j < 3; ++j) {
            std::cout << getColorChar(faces[2][i][j]) << " ";
        }
        std::cout << " ";
        
        // FRONT
        for (int j = 0; j < 3; ++j) {
            std::cout << getColorChar(faces[4][i][j]) << " ";
        }
        std::cout << " ";
        
        // RIGHT
        for (int j = 0; j < 3; ++j) {
            std::cout << getColorChar(faces[3][i][j]) << " ";
        }
        std::cout << " ";
        
        // BACK
        for (int j = 0; j < 3; ++j) {
            std::cout << getColorChar(faces[5][i][j]) << " ";
        }
        std::cout << "\n";
    }
    
    std::cout << "\n";
    
    // Display DOWN face
    std::cout << "      DOWN (Yellow)\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << "      ";
        for (int j = 0; j < 3; ++j) {
            std::cout << getColorChar(faces[1][i][j]) << " ";
        }
        std::cout << "\n";
    }
    
    std::cout << "\nMoves: " << moveCount << "\n";
}

bool RubiksCube::isSolved() const {
    for (int f = 0; f < 6; ++f) {
        Color faceColor = faces[f][0][0];
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (faces[f][i][j] != faceColor) {
                    return false;
                }
            }
        }
    }
    return true;
}

void RubiksCube::shuffle(int moves) {
    srand(static_cast<unsigned int>(time(nullptr)));
    std::cout << "Shuffling cube with " << moves << " random moves...\n";
    
    int savedMoveCount = moveCount;
    moveHistory.clear();
    
    for (int i = 0; i < moves; ++i) {
        int move = rand() % 12;
        switch (move) {
            case 0:  rotateU(true); break;
            case 1:  rotateU(false); break;
            case 2:  rotateD(true); break;
            case 3:  rotateD(false); break;
            case 4:  rotateL(true); break;
            case 5:  rotateL(false); break;
            case 6:  rotateR(true); break;
            case 7:  rotateR(false); break;
            case 8:  rotateF(true); break;
            case 9:  rotateF(false); break;
            case 10: rotateB(true); break;
            case 11: rotateB(false); break;
        }
    }
    
    moveCount = 0;
    std::cout << "Cube shuffled! Good luck!\n";
}

void RubiksCube::showMoveHistory() const {
    std::cout << "\nMove history: ";
    for (size_t i = 0; i < moveHistory.size(); ++i) {
        std::cout << moveHistory[i];
        if (i < moveHistory.size() - 1) std::cout << " ";
    }
    std::cout << "\n";
}

void RubiksCube::processMove(const std::string& move) {
    if (move == "U") rotateU(true);
    else if (move == "U'") rotateU(false);
    else if (move == "D") rotateD(true);
    else if (move == "D'") rotateD(false);
    else if (move == "L") rotateL(true);
    else if (move == "L'") rotateL(false);
    else if (move == "R") rotateR(true);
    else if (move == "R'") rotateR(false);
    else if (move == "F") rotateF(true);
    else if (move == "F'") rotateF(false);
    else if (move == "B") rotateB(true);
    else if (move == "B'") rotateB(false);
    else {
        std::cout << "Invalid move: " << move << "\n";
    }
}
