#ifndef RUBIKSCUBE_H
#define RUBIKSCUBE_H

#include <vector>
#include <string>
#include <iostream>

// Enum for colors
enum class Color {
    WHITE,   // Top face
    YELLOW,  // Bottom face
    RED,     // Front face
    ORANGE,  // Back face
    GREEN,   // Right face
    BLUE     // Left face
};

// Enum for faces
enum class Face {
    UP,      // U
    DOWN,    // D
    LEFT,    // L
    RIGHT,   // R
    FRONT,   // F
    BACK     // B
};

class RubiksCube {
private:
    // 6 faces, each with 3x3 grid of colors
    Color faces[6][3][3];
    int moveCount;
    std::vector<std::string> moveHistory;

    // Helper functions
    void rotateFaceClockwise(Face face);
    void rotateFaceCounterClockwise(Face face);
    void rotateEdges(int face1, int row1, int col1,
                     int face2, int row2, int col2,
                     int face3, int row3, int col3,
                     int face4, int row4, int col4);

public:
    RubiksCube();
    void reset();
    void shuffle(int moves = 20);
    
    // Face rotation methods
    void rotateU(bool clockwise = true);
    void rotateD(bool clockwise = true);
    void rotateL(bool clockwise = true);
    void rotateR(bool clockwise = true);
    void rotateF(bool clockwise = true);
    void rotateB(bool clockwise = true);
    
    // Display methods
    void display() const;
    void displayFace(Face face) const;
    
    // Game state methods
    bool isSolved() const;
    int getMoveCount() const { return moveCount; }
    void showMoveHistory() const;
    
    // Access face colors (for GUI)
    Color getFaceColor(int face, int row, int col) const {
        if (face >= 0 && face < 6 && row >= 0 && row < 3 && col >= 0 && col < 3) {
            return faces[face][row][col];
        }
        return Color::WHITE;
    }
    
    // Utility
    std::string getColorChar(Color c) const;
    void processMove(const std::string& move);
};

#endif // RUBIKSCUBE_H
