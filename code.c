#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>

int main() {
    // Setup
    system("mode con: cols=50 lines=25");
    system("chcp 65001>nul");
    
    // Hide cursor
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
    
    // Game variables
    int bird = 10;
    int pipe = 30;
    int score = 0;
    char gameState = 0; // 0=menu, 1=playing, 2=game over
    
    // Draw static screen once
    printf("==================================\n");
    printf("         FLAPPY BIRD              \n");
    printf("==================================\n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("                                  \n");
    printf("==================================\n");
    printf("                                  \n");
    printf("                                  \n");
    printf("==================================\n");
    
    // Initial position
    COORD pos;
    pos.X = 10;
    pos.Y = 5;
    SetConsoleCursorPosition(hConsole, pos);
    printf(">");
    
    // Instructions
    pos.X = 0;
    pos.Y = 22;
    SetConsoleCursorPosition(hConsole, pos);
    printf("SPACE=Start/Jump  R=Restart  Q=Quit");
    
    // Wait for start
    while(gameState == 0) {
        if(GetAsyncKeyState(VK_SPACE) & 0x8000) {
            gameState = 1;
            Sleep(200);
        }
        Sleep(50);
    }
    
    // Game loop
    while(1) {
        // Update score
        pos.X = 30;
        pos.Y = 0;
        SetConsoleCursorPosition(hConsole, pos);
        printf("Score: %d  ", score);
        
        // Check quit
        if(GetAsyncKeyState('Q') & 0x8000) break;
        
        // Check restart
        if(GetAsyncKeyState('R') & 0x8000) {
            bird = 10;
            pipe = 30;
            score = 0;
            gameState = 1;
            
            // Clear pipe
            for(int i = 5; i <= 15; i++) {
                pos.X = pipe;
                pos.Y = i;
                SetConsoleCursorPosition(hConsole, pos);
                printf(" ");
            }
            
            Sleep(200);
        }
        
        if(gameState == 1) {
            // Clear old bird
            pos.X = 10;
            pos.Y = bird;
            SetConsoleCursorPosition(hConsole, pos);
            printf(" ");
            
            // Jump
            if(GetAsyncKeyState(VK_SPACE) & 0x8000) {
                bird -= 2;
                if(bird < 5) bird = 5;
                Sleep(150);
            }
            
            // Gravity
            bird += 1;
            if(bird > 15) bird = 15;
            
            // Draw new bird
            pos.X = 10;
            pos.Y = bird;
            SetConsoleCursorPosition(hConsole, pos);
            printf(">");
            
            // Clear old pipe
            if(pipe < 40) {
                for(int i = 5; i <= 15; i++) {
                    pos.X = pipe + 1;
                    pos.Y = i;
                    SetConsoleCursorPosition(hConsole, pos);
                    printf(" ");
                }
            }
            
            // Move pipe
            pipe--;
            
            // Draw new pipe
            if(pipe >= 0) {
                for(int i = 5; i <= 15; i++) {
                    pos.X = pipe;
                    pos.Y = i;
                    SetConsoleCursorPosition(hConsole, pos);
                    if(i < 8 || i > 12) {
                        printf("#");
                    } else {
                        printf(" ");
                    }
                }
            }
            
            // Reset pipe
            if(pipe < 0) {
                pipe = 40;
                score += 5;
            }
            
            // Collision check
            if(pipe == 10) {
                if(bird < 8 || bird > 12) {
                    gameState = 2;
                    pos.X = 10;
                    pos.Y = 18;
                    SetConsoleCursorPosition(hConsole, pos);
                    printf("GAME OVER! Press R to restart");
                }
            }
        }
        
        // Game state message
        pos.X = 0;
        pos.Y = 20;
        SetConsoleCursorPosition(hConsole, pos);
        if(gameState == 1) {
            printf("Playing... Score: %d           ", score);
        } else if(gameState == 2) {
            printf("Game Over! Press R to restart ");
        }
        
        Sleep(120); // Game speed
    }
    
    // Clean exit
    system("cls");
    printf("\n\nGame ended. Final score: %d\n\n", score);
    
    return 0;
}
