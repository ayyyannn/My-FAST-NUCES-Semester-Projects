#include <iostream>
#include <fstream>
#include <cstdlib>
#include <windows.h>
#include "help.h"
using namespace std;


int whichKey = 0;
int lives = 3;
int score = 0;
bool aliensMoved = false;
bool isPaused = false;
float playerX = 80, playerY = 600; //player starting position
//aliens
const int rows = 5, cols = 10;
bool aliensActive[rows][cols];
int aliensX[rows][cols], aliensY[rows][cols];
int alienMoveCounter = 0;
//bullet
const int maxBullets = 10;
bool bulletActive[maxBullets];
float bulletX[maxBullets];
float bulletY[maxBullets];


void initializeAliens();
void drawAliens();
void moveAliens();
void updateBullets();
bool checkCollision(float playerX, float playerY);
int Quit();
void togglePause();
void drawGameOver(bool won);
void drawGameState(int playerX, int playerY);
void initializeBullets();
void shootBullet(float x, float y);
void displayTopScores();


void initializePlayer() {
    playerX = 80;
    playerY = 600;
}
//score saving
void saveScores(int score) {
    ofstream outFile("highscores.txt", ios::app);
    if (outFile.is_open()) {
        outFile << score << endl;
        outFile.close();
    }
}


void loadGame() {
    //alien data load
    ifstream alienFile("aliendata.txt");
    if (alienFile.is_open()) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                alienFile >> aliensActive[i][j]
                    >> aliensX[i][j]
                    >> aliensY[i][j];
            }
        }
        alienFile.close();
    }


    //player load
    ifstream playerFile("playerinfo.txt");
    if (playerFile.is_open()) {
        playerFile >> playerX >> playerY;
        playerFile >> lives;
        playerFile >> score;
        playerFile.close();
    }
}




void saveGame() {
    //save alien
    ofstream alienFile("aliendata.txt");
    if (alienFile.is_open()) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                alienFile << aliensActive[i][j] << " "
                    << aliensX[i][j] << " "
                    << aliensY[i][j] << " ";
            }
            alienFile << "\n";
        }
        alienFile.close();
    }


    //save player
    ofstream playerFile("playerinfo.txt");
    if (playerFile.is_open()) {
        playerFile << playerX << " " << playerY << "\n";
        playerFile << lives << "\n";
        playerFile << score << "\n";
        playerFile.close();
    }
    cout << "PROGRESS SAVED SUCCESFULLY" << endl;
}


int gameloop() {
    initializePlayer();
    initializeAliens();
    initializeBullets();








    while (lives > 0) {
        bool keyPressed = isKeyPressed(whichKey);
        drawText(50, 620, 50, 255, 255, 255, "Space Invaders", false, 0);


        if (!isPaused) {






            myRect(20, 300, 1850, 900, 255, 255, 255, 0, 0, 0);






            // move the aliens and check if collodes with player
            moveAliens();
            if (checkCollision(playerX, playerY)) {
                lives--;
                if (lives <= 0) {
                    drawGameOver(false);
                    return 0;
                }
            }
            bool allAliensInactive = true;//player killed all aliens
            for (int i = 0; i < rows; ++i) {
                for (int j = 0; j < cols; ++j) {
                    if (aliensActive[i][j]) {
                        allAliensInactive = false;
                        break;
                    }
                }
                if (!allAliensInactive) break;
            }


            if (allAliensInactive) {
                drawGameOver(true);
                return 0;
            }
            // Update and draw game state
            updateBullets();
            drawGameState(playerX, playerY);
            drawAliens();
        }


        //keybinds


        if (keyPressed) {
            if (whichKey == 1 && playerX > 80) { //left
                playerX -= 10;
            }
            else if (whichKey == 2 && playerY > 310) { //up
                playerY -= 10;
            }
            else if (whichKey == 3 && playerX < 1800) { //right
                playerX += 10;
            }
            else if (whichKey == 4 && playerY < 870) { //down
                playerY += 10;
            }
            else if (whichKey == 6) { //shoot
                shootBullet(playerX + 50, playerY + 10);
            }
            else if (whichKey == 7) { //pause
                togglePause();
            }
        }


        Sleep(50); //delay to reduce flickering
    }


    drawGameOver(false);
    return 0;
}
int newgameloop() {
    //same as original gameloop but loads aliens
    loadGame();
    initializeBullets();




    myRect(10000, 0, 0, 100000, 0, 0, 0);


    while (lives > 0) {
        bool keyPressed = isKeyPressed(whichKey);
        drawText(50, 620, 50, 255, 255, 255, "Space Invaders", false, 0);


        if (!isPaused) {






            myRect(20, 300, 1850, 900, 255, 255, 255, 0, 0, 0);








            moveAliens();
            if (checkCollision(playerX, playerY)) {
                lives--;
                if (lives <= 0) {
                    drawGameOver(false);
                    return 0;
                }
            }
            bool allAliensInactive = true;
            for (int i = 0; i < rows; ++i) {
                for (int j = 0; j < cols; ++j) {
                    if (aliensActive[i][j]) {
                        allAliensInactive = false;
                        break;
                    }
                }
                if (!allAliensInactive) break;
            }


            if (allAliensInactive) {
                drawGameOver(true);
                return 0;
            }


            updateBullets();
            drawGameState(playerX, playerY);
            drawAliens();
        }






        if (keyPressed) {
            if (whichKey == 1 && playerX > 80) {
                playerX -= 10;
            }
            else if (whichKey == 2 && playerY > 310) {
                playerY -= 10;
            }
            else if (whichKey == 3 && playerX < 1800) {
                playerX += 10;
            }
            else if (whichKey == 4 && playerY < 870) {
                playerY += 10;
            }
            else if (whichKey == 6) {
                shootBullet(playerX + 50, playerY + 10);
            }
            else if (whichKey == 7) {
                togglePause();
            }
        }


        Sleep(50);
    }


    drawGameOver(false);
    return 0;
}




int Menu() {


    int choice = 0;


    myRect(10000, 0, 0, 100000, 0, 0, 0);
    myRect(1160, 270, 690, 400, 255, 255, 255);
    myRect(1250, 420, 640, 560, 255, 255, 255);
    myRect(1310, 580, 580, 720, 255, 255, 255);
    myRect(1190, 740, 690, 850, 255, 255, 255);
    while (choice == 0) {
        drawText(50, 620, 50, 255, 255, 255, "Space Invaders", false, 0);
        drawText(40, 760, 300, 255, 0, 0, "P TO PLAY", false, 0);
        drawText(40, 680, 450, 0, 255, 0, "L TO Loadgame", false, 0);
        drawText(40, 630, 600, 0, 0, 255, "H For highscores", false, 0);
        drawText(40, 720, 750, 255, 255, 0, "Q To Quit", false, 0);
        bool keyPressed = isKeyPressed(whichKey);
        if (keyPressed) {
            if (whichKey == 8) {                     //play new game 
                myRect(10000, 0, 0, 100000, 0, 0, 0);
                gameloop();




            }
            if (whichKey == 13) {  //highscore
                displayTopScores();
            }
            if (whichKey == 9) {  //load game
                cout << "SAVED GAME LOADED" << endl;
                newgameloop();
            }
            if (whichKey == 12) {//quitgame
                system("cls");
                myRect(0, 0, 2000, 2000, 255, 255, 255, 0, 0, 0);
                drawText(40, 520, 450, 255, 0, 0, "THANK YOU FOR PLAYING", false);
                drawText(20, 600, 550, 255, 0, 0, "(PRESS ANY KEY TO CLOSE THE GAME)", false);
                return 0;




            }
        }


    }
    system("cls");
}


int main() {


    Sleep(2000);//2 second delay for fullscreen
    Menu();
}


//sets aliens to default position
void initializeAliens() {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            aliensActive[i][j] = true;
            aliensX[i][j] = 1700 - j * 80;
            aliensY[i][j] = 350 + i * 100;
        }
    }
}
//bullet to default position
void initializeBullets() {
    for (int i = 0; i < maxBullets; ++i) {
        bulletActive[i] = false;
        bulletX[i] = -1;
        bulletY[i] = -1;
    }
}
//shhots bullets
void shootBullet(float x, float y) {
    for (int i = 0; i < maxBullets; ++i) {
        if (!bulletActive[i]) {
            bulletActive[i] = true;
            bulletX[i] = x;
            bulletY[i] = y;
            break;
        }
    }
}
//makes aliens
void drawAliens() {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (aliensActive[i][j]) {
                myEllipse(aliensX[i][j], aliensY[i][j], aliensX[i][j] + 60, aliensY[i][j] + 50, 0, 255, 0);
            }
        }
    }
}
//moves the aliens
void moveAliens() {
    if (++alienMoveCounter < 5) return; //speed of the aliens
    alienMoveCounter = 0;




    for (int i = 0; i < rows; ++i) {


        for (int j = 0; j < cols; ++j) {


            if (aliensActive[i][j]) {
                aliensX[i][j] -= 10; //moves aliens by 10 to the left




                // Checks if alien reaches left side of the screen
                if (aliensX[i][j] <= 30) {
                    drawGameOver(false);
                    exit(0);
                }
            }


        }


    }




}




void updateBullets() {
    for (int i = 0; i < maxBullets; ++i) {
        if (bulletActive[i]) {
            //clear old bullet
            myRect(bulletX[i], bulletY[i], bulletX[i] + 10, bulletY[i] + 5, 0, 0, 0);


            //check collison of bullet
            for (int row = 0; row < rows; ++row) {
                for (int col = 0; col < cols; ++col) {
                    if (aliensActive[row][col] &&
                        bulletX[i] < aliensX[row][col] + 60 && bulletX[i] + 10 > aliensX[row][col] &&
                        bulletY[i] < aliensY[row][col] + 50 && bulletY[i] + 5 > aliensY[row][col]) {
                        //delete bullet and alien
                        aliensActive[row][col] = false;
                        bulletActive[i] = false;


                        //increase score by 10
                        score += 10;




                        break;
                    }
                }
                if (!bulletActive[i]) break;
            }


            //if bullet exists it moves
            if (bulletActive[i]) {
                bulletX[i] += 15; //bullet speed
                if (bulletX[i] >= 1850) { //delete bullet when out of the screen
                    bulletActive[i] = false;
                }
                else {
                    myRect(bulletX[i], bulletY[i], bulletX[i] + 10, bulletY[i] + 5, 0, 255, 0); //make nwe bullet
                }
            }
        }
    }
}


//check collision of player with alien
bool checkCollision(float playerX, float playerY) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (aliensActive[i][j] &&
                aliensX[i][j] < playerX + 65 && aliensX[i][j] + 60 > playerX &&
                aliensY[i][j] < playerY + 20 && aliensY[i][j] + 50 > playerY) {
                aliensActive[i][j] = false; //delete the alien
                return true;
            }
        }
    }
    return false;
}


void togglePause() {
    isPaused = !isPaused;


    if (isPaused) {
        myRect(10000, 0, 0, 100000, 0, 0, 0);
        myRect(1260, 270, 640, 400, 255, 255, 255);
        myRect(1250, 420, 640, 560, 255, 255, 255);
        myRect(1150, 580, 700, 720, 255, 255, 255);


        int i = 0;
        while (i == 0) {
            drawText(50, 690, 50, 255, 255, 255, "Game Paused", false, 0);


            drawText(40, 720, 300, 235, 0, 0, "ESC TO Resume", false, 0);
            drawText(40, 680, 450, 0, 255, 0, "S TO savegame", false, 0);


            drawText(40, 760, 600, 255, 255, 0, "Q to Quit", false, 0);


            bool keyPressed = isKeyPressed(whichKey);
            if (keyPressed) {
                if (whichKey == 7) {  //pause
                    togglePause();
                    myRect(10000, 0, 0, 100000, 0, 0, 0);
                    break;


                }


                if (whichKey == 10) { //savegame
                    saveGame();
                }
                if (whichKey == 12) //quit
                {
                    system("cls");
                    myRect(0, 0, 2000, 2000, 255, 255, 255, 0, 0, 0);
                    drawText(40, 520, 450, 255, 255, 255, "THANK YOU FOR PLAYING", false);
                    drawText(20, 600, 550, 255, 0, 0, "(PRESS ANY KEY TO CLOSE THE GAME)", false);
                    exit(0);
                }




            }
        }


    }
}
int Quit() {
    return 0;
}




void drawGameOver(bool won) {
    myRect(10000, 0, 0, 100000, 0, 0, 0);
    if (won) { //check if player won
        drawText(50, 800, 450, 255, 0, 0, "YOU WIN!", false);
    }
    if (won == false) {
        drawText(50, 800, 450, 255, 0, 0, "GAME OVER", false);
    }
    saveScores(score);
    lives = 3;
    score = 0;
    Sleep(1000);
    Menu();


}
int prevscore = 0;


void drawGameState(int playerX, int playerY) {




    if (prevscore != score) {
        myRect(1245, 150, 1600, 300, 0, 0, 0);//score area
        prevscore = score;
    }




    drawText(30, 150, 200, 255, 255, 255, "lives: ", false, 0);
    int distance = 100;
    for (int i = 0; i < 3; ++i) {
        if (i < lives) {
            //red ellipse for life
            myEllipse(430 + i * distance, 265, 350 + i * distance, 190, 255, 255, 255, 255, 0, 0);
        }
        else {
            //delete ellipse
            myEllipse(430 + i * distance, 265, 350 + i * distance, 190, 255, 255, 255, 0, 0, 0);
        }
    }


    // Update score area
    drawText(30, 1250, 200, 255, 255, 255, "Score: ", true, score);


    //graphics of spaceship
      //booster of the ship
    myLine(playerX - 30, playerY, playerX - 30, playerY + 20, 0, 0, 255);
    myLine(playerX - 30, playerY + 20, playerX, playerY + 10, 0, 0, 255);
    myLine(playerX, playerY + 10, playerX - 30, playerY, 0, 0, 255);
    //nozzle for bullets
    myRect(playerX - 10, playerY, playerX + 55, playerY + 20, 0, 0, 255, 0, 0, 255);
    //fire 
    myLine(playerX - 40, playerY, playerX - 50, playerY, 255, 165, 0);
    myLine(playerX - 40, playerY + 20, playerX - 50, playerY + 20, 255, 165, 0);
    myLine(playerX - 40, playerY + 10, playerX - 50, playerY + 10, 255, 255, 0);
    //spaceship
    myRect(playerX + 55, playerY + 5, playerX + 65, playerY + 15, 0, 0, 255, 0, 0, 255);
}


void displayTopScores() {
    int scores[100]; //store 100 scores
    int numScores = 0;


    //read scores file
    ifstream inFile("highscores.txt");
    if (!inFile) {
        cout << "file not found" << endl;


    }


    while (inFile >> scores[numScores] && numScores < 100) {
        numScores++;
    }
    inFile.close();


    //highest scores algorithm
    for (int i = 0; i < numScores - 1; ++i) {
        for (int j = 0; j < numScores - i - 1; ++j) {
            if (scores[j] < scores[j + 1]) {
                int temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
            }
        }
    }




    myRect(10000, 0, 0, 100000, 0, 0, 0);
    myRect(1160, 270, 690, 900, 255, 255, 255);
    myRect(1490, 860, 1180, 720, 255, 255, 255);
    while (true) {


        drawText(50, 720, 50, 255, 255, 255, "HighScores:", false, 0);
        drawText(30, 1190, 750, 255, 255, 0, "B to Back", false, 0);
        bool keyPressed = isKeyPressed(whichKey);
        if (keyPressed) {
            if (whichKey == 14) {
                Menu();
                break;
            }
        }
        //show top 5 scores
        int displayCount;
        if (numScores < 5) {
            displayCount = numScores;
        }
        else {
            displayCount = 5;
        }
        for (int i = 0; i < displayCount; ++i) {


            drawText(30, 880, 300 + 100 * i, 255, 0, 0, "", true, scores[i]);
        }
    }


}