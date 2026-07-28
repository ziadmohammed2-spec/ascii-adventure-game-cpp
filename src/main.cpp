#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;

const int mapR = 200;
const int mapC = 950;
const int MAXBULLETS = 20;

const int HERO_H = 11;
const int HERO_W = 14;



struct Enmey
{
    int dir;
    int RE;
    int CE;
    int powerDamage;
    int ctCoin = 1;
    int healthy;
    int sHealthy;
    int ctTime = 0;
    int ctFullTime = 0;

    int hitTop = 0;
    int hitBottom = 0;
    int hitLeft = 0;
    int hitRight = 0;
};


void DrawTile(char X[][mapC], int rS, int rE, int cS, int cE)
{
    int  ct = 0;
    for (int r = rS; r < rS + rE; r++)
    {
        int c = cS;
        int a = c + 3;
        int b = c + 5;
        for (; c < cE; c++)
        {
            if (ct == 0)
            {
                X[r][c] = (char)196;
                if (a == c)
                {
                    X[r][c] = 194;
                    a += 5;
                }
            }
            if (ct == 1)
            {
                X[r][c] = 196;
                if (a == c)
                {
                    X[r][c] = 193;
                    a += 5;
                }
                if (b == c)
                {
                    X[r][c] = 194;
                    b += 5;
                }
            }
            if (ct == 2)
            {
                X[r][c] = 196;
                if (b == c)
                {
                    X[r][c] = 193;
                    b += 5;
                }
            }
        }
        ct++;
    }


}
void DrawWall(char X[][mapC], int rS, int rE, int C, int i)
{
    for (int r = rS; r > rE; r--)
    {

        X[r][C + 0] = 195;
        X[r][C + 3] = 180;

    }

    for (int r = rS; r > rE; r--)
    {
        if (i == 1 || i == 2)
        {
            X[r][C + i] = 196;
        }
    }
    X[rS][C + 0] = 192;
    X[rS][C + 3] = 217;

    X[rE + 1][C + 0] = 218;
    X[rE + 1][C + 3] = 191;
}
void FillMatrxiByMyBackGround(char X[][mapC], int isEnmeyDead)
{
    for (int r = 0; r < mapR; r++)
        for (int c = 0; c < mapC; c++)
            X[r][c] = ' ';

    for (int c = 0; c < mapC; c++)
    {
        X[0][c] = 196;
        X[mapR - 1][c] = 196;
    }

    X[0][0] = 218;
    X[0][mapC - 1] = 191;
    X[mapR - 1][0] = 192;
    X[mapR - 1][mapC - 1] = 217;

    for (int r = 1; r < mapR; r++)
    {
        X[r][0] = 179;
        X[r][mapC - 1] = 179;
    }
    DrawTile(X, mapR - 20, 3, 1, 120);

    if (isEnmeyDead)
    {
        int RLadd = mapR - 20;
        int CLadd = 125;
        for (int i = 0; i < 5; i++)
        {
            int  ct = 0;
            for (int r = RLadd; r > RLadd - 3; r--)
            {
                int a = CLadd + 3;
                int k = CLadd + 5;
                for (int c = CLadd; c < CLadd + 10; c++)
                {
                    if (ct == 0)
                    {
                        X[r][c] = 196;
                        if (a == c)
                        {
                            X[r][c] = 193;
                            a += 5;
                        }
                    }
                    if (ct == 1)
                    {
                        X[r][c] = 196;
                        if (a == c)
                        {
                            X[r][c] = 194;
                            a += 5;
                        }
                        if (k == c)
                        {
                            X[r][c] = 193;
                            k += 5;
                        }
                    }
                    if (ct == 2)
                    {
                        X[r][c] = 196;
                        if (k == c)
                        {
                            X[r][c] = 194;
                            k += 5;
                        }
                    }
                }
                ct++;
            }
            RLadd -= 3;
            CLadd += 10;
        }
    }

    for (int i = 0; i < 4; i++)
    {
        DrawWall(X, mapR - 1, mapR - 35, 175, i);
    }
    DrawTile(X, mapR - 23, 3, 179, 300);

    for (int i = 0; i < 4; i++)
    {

        DrawWall(X, mapR - 21, mapR - 38, 300, i);

    }
    DrawTile(X, mapR - 37, 3, 304, 320);


    for (int i = 0; i < 4; i++)
    {

        DrawWall(X, mapR - 21, mapR - 38, 320, i);

    }

    DrawTile(X, mapR - 23, 3, 324, 378);



    for (int i = 0; i < 4; i++)
    {

        DrawWall(X, mapR - 21, mapR - 38, 378, i);

    }
    DrawTile(X, mapR - 37, 3, 382, 700);



    DrawTile(X, mapR - 65, 3, 550, 700);



    for (int i = 0; i < 4; i++)
    {

        DrawWall(X, mapR - 65, mapR - 90, 550, i);

    }

    DrawTile(X, mapR - 90, 3, 550, 700);



    for (int i = 0; i < 4; i++)
    {

        DrawWall(X, mapR - 8, mapR - 81, 746, i);

    }


    for (int i = 0; i < 4; i++)
    {

        DrawWall(X, mapR - 8, mapR - 81, 900, i);

    }
    DrawTile(X, mapR - 10, 3, 750, 900);

    DrawTile(X, mapR - 80, 3, 750, 900);


}
void switchToNextEnmey(Enmey& E, int& N)
{
    if (N < 5)
    {
        if (E.healthy <= 0)
        {
            N++;
        }
    }
    if (N == 1)
    {
        N = 2;
    }
}
void DispToscreen(char X[][mapC], int RH, int CH, int& ctPowerHero, int& ctCoinHero, Enmey& E)
{

    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(consoleHandle, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(consoleHandle, &cursorInfo);

    system("cls");
    // this is the screen valus
    const int view_R = 40;
    const int view_C = 155;
    char ScreenView[view_R][view_C];


    // hero camera
    int camR = RH - view_R / 2;
    int camC = CH - view_C / 2;

    if (CH >= 740)
    {
        camC = 745;
    }

    if ((RH >= mapR - 48 && RH <= mapR - 38) && (CH >= 400 && CH < 700))
    {
        camR = (mapR - 38) - view_R + 7;
    }

    else if ((RH >= mapR - 76 && RH <= mapR - 66) && (CH > 550 && CH <= 700))
    {
        camR = (mapR - 66) - view_R + 7;
    }
    else if ((RH >= mapR - 21 && RH <= mapR - 11) && CH >= 740)
    {
        camR = (mapR - 11) - view_R;
        camC = 745;
    }



    if (camR < 0) camR = 0;
    if (camC < 0) camC = 0;
    if (view_R + camR > mapR) camR = mapR - view_R;
    if (view_C + camC > mapC) camC = mapC - view_C;
    // map (screenview)
    for (int r = 0; r < view_R; r++)
        for (int c = 0; c < view_C; c++)
            ScreenView[r][c] = X[r + camR][c + camC];
    //bar
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < view_C; c++)
        {
            if (r == 0 || r == 2) ScreenView[r][c] = 196;
            else if (c == 0 || c == view_C - 1) ScreenView[r][c] = 179;
            else ScreenView[r][c] = ' ';
        }

    ScreenView[0][0] = 218;
    ScreenView[0][view_C - 1] = 191;
    ScreenView[2][0] = 192;
    ScreenView[2][view_C - 1] = 217;


    ScreenView[1][2] = 'C';
    ScreenView[1][3] = 'O';
    ScreenView[1][4] = 'I';
    ScreenView[1][5] = 'N';
    ScreenView[1][6] = 'S';
    ScreenView[1][7] = ':';
    ScreenView[1][8] = ' ';
    ScreenView[1][9] = ctCoinHero + '0';
    ScreenView[1][10] = ' ';
    ScreenView[1][11] = '$';
    ScreenView[1][12] = '$';


    ScreenView[1][20] = 'P';
    ScreenView[1][21] = 'O';
    ScreenView[1][22] = 'W';
    ScreenView[1][23] = 'E';
    ScreenView[1][24] = 'R';
    ScreenView[1][25] = ':';
    ScreenView[1][26] = ' ';
    //full power
    for (int i = 0; i < 8 * 2; i += 1)
    {
        ScreenView[1][27 + i] = 177;
    }
    //power on the situation 

    for (int i = 0; i < ctPowerHero * 2; i += 1)
    {
        ScreenView[1][27 + i] = 219;
    }



    ScreenView[1][view_C - 58] = 'E';
    ScreenView[1][view_C - 57] = 'N';
    ScreenView[1][view_C - 56] = 'E';
    ScreenView[1][view_C - 55] = 'M';
    ScreenView[1][view_C - 54] = 'Y';
    ScreenView[1][view_C - 52] = ':';
    for (int i = 0; i < E.sHealthy * 3; i += 1)
    {

        ScreenView[1][view_C - 50 + i] = 177;
    }

    for (int i = 0; i < E.healthy * 3; i += 1)
    {
        ScreenView[1][view_C - 50 + i] = 219;
    }


    for (int r = 0; r < view_R; r++)
    {
        for (int c = 0; c < view_C; c++)
            cout << ScreenView[r][c];
        cout << endl;
    }
}

void MoveElephant(int& RE, int& CE, int& dir)
{
    if (dir == 1)
    {
        if (CE < 50) CE += 4;
        else dir = -1;
    }
    else
    {
        if (CE > 5) CE -= 4;
        else dir = 1;
    }
}

void MoveDragon(int& RH, int& CH, int& dir)
{
    if (RH > mapR - 5 && CH > 520)
    {
        dir = 0;
    }
    if ((RH <= mapR - 3 && RH >= mapR - 10) && (CH >= 520 && CH <= 590));


}

void dangerNear(char X[][mapC], Enmey& E, int& RH, int& CH, int& ctPowerHero)
{
    int H = 15;
    int W = 48;
    int checkCol;
    int nextColE;
    int nextDirE;
    int nextRowH = RH - 3;
    int nextColH;
    if (E.dir == 1)
    {
        checkCol = E.CE + W;
        nextColE = 650;
        nextDirE = -1;
        nextColH = E.CE + W + 10;
    }
    else
    {
        checkCol = E.CE + 22;
        nextColE = 550;
        nextDirE = 1;
        nextColH = E.CE;

    }
    int ct = 0;
    for (int r = E.RE - 9; r > E.RE - H - 9; r--)
    {
        if (X[r][checkCol] != ' ')
        {
            E.healthy -= 5;
            if (E.healthy > 0)
            {
                E.dir = nextDirE;
                E.CE = nextColE;
                RH = nextRowH;
                CH = nextColH;
                ctPowerHero -= 2;
                break;
            }
        }

    }


}
void MoveBoat(int& RH, int& CH,
    int& RB, int& CB,
    int& dirBoat,
    int& heroAtBoat,
    int& boatPickupCD)
{
    int boatSpeed = 8;
    int leftLimit = 178;
    int rightLimit = 240;

    int heroOffR = 1;
    int heroOffC = 29;

    int pickupMarginLeft = 10;
    int pickupWidthRight = 90;
    int pickupHeight = 3;

    int dropCH = 300;
    int dropCooldownFrames = 15;

    CB += dirBoat * boatSpeed;

    if (CB <= leftLimit)
    {
        CB = leftLimit;
        dirBoat = 1;
    }
    else if (CB >= rightLimit)
    {
        CB = rightLimit;
        dirBoat = -1;
    }

    if (boatPickupCD > 0) boatPickupCD--;

    if (heroAtBoat == 1)
    {
        RH = RB + heroOffR;
        CH = CB + heroOffC;

        if (CB == rightLimit)
        {
            heroAtBoat = 0;

            RH = RB + heroOffR - 3;
            CH = dropCH;

            boatPickupCD = dropCooldownFrames;
            return;
        }

        return;
    }

    if (boatPickupCD > 0) return;

    int pickupLeft = CB - pickupMarginLeft;
    int pickupRight = CB + pickupWidthRight;

    if (CH >= pickupLeft && CH <= pickupRight &&
        RH >= RB - pickupHeight && RH <= RB + pickupHeight)
    {
        heroAtBoat = 1;

        RH = RB + heroOffR;
        CH = CB + heroOffC;
    }
}
void DrawGrave(char RIP[][mapC], int R, int C)
{
    RIP[R - 7][C + 12] = '.';
    RIP[R - 7][C + 13] = '-';
    RIP[R - 7][C + 14] = '\'';
    RIP[R - 7][C + 15] = '~';
    RIP[R - 7][C + 16] = '~';
    RIP[R - 7][C + 17] = '~';
    RIP[R - 7][C + 18] = '`';
    RIP[R - 7][C + 19] = '-';
    RIP[R - 7][C + 20] = '.';

    RIP[R - 6][C + 9] = '.';
    RIP[R - 6][C + 10] = '\'';
    RIP[R - 6][C + 20] = '`';
    RIP[R - 6][C + 21] = '.';

    RIP[R - 5][C + 9] = '|';
    RIP[R - 5][C + 12] = 'R';
    RIP[R - 5][C + 15] = 'I';
    RIP[R - 5][C + 18] = 'P';
    RIP[R - 5][C + 21] = '|';

    RIP[R - 4][C + 9] = '|';
    RIP[R - 4][C + 21] = '|';

    RIP[R - 3][C + 9] = '|';
    RIP[R - 3][C + 21] = '|';

    RIP[R - 2][C + 9] = '|';
    RIP[R - 2][C + 21] = '|';

    RIP[R - 1][C + 9] = '|';
    RIP[R - 1][C + 21] = '|';

    RIP[R - 0][C + 9] = '|';
    RIP[R - 0][C + 10] = '_';
    RIP[R - 0][C + 11] = '_';
    RIP[R - 0][C + 12] = '_';
    RIP[R - 0][C + 13] = '_';
    RIP[R - 0][C + 14] = '_';
    RIP[R - 0][C + 15] = '_';
    RIP[R - 0][C + 16] = '_';
    RIP[R - 0][C + 17] = '_';
    RIP[R - 0][C + 18] = '_';
    RIP[R - 0][C + 19] = '_';
    RIP[R - 0][C + 20] = '_';
    RIP[R - 0][C + 21] = '|';
}

void DrawElephant(char Elef1[][mapC], int R, int C, int dir)
{
    if (dir == 1)
    {
        Elef1[R - 19][C + 0] = '.';
        Elef1[R - 19][C + 1] = '\'';
        Elef1[R - 19][C + 3] = '`';
        Elef1[R - 19][C + 4] = '\'';
        Elef1[R - 19][C + 5] = '.';
        Elef1[R - 18][C + 21] = '/';
        Elef1[R - 18][C + 28] = '\\';
        Elef1[R - 18][C + 30] = '`';
        Elef1[R - 18][C + 31] = '\'';
        Elef1[R - 18][C + 32] = '"';
        Elef1[R - 18][C + 33] = '-';
        Elef1[R - 18][C + 34] = ',';
        Elef1[R - 17][C + 4] = '.';
        Elef1[R - 17][C + 5] = '-';
        Elef1[R - 17][C + 6] = '\'';
        Elef1[R - 17][C + 7] = '\'';
        Elef1[R - 17][C + 8] = '\'';
        Elef1[R - 17][C + 9] = '\'';
        Elef1[R - 17][C + 10] = '-';
        Elef1[R - 17][C + 11] = '-';
        Elef1[R - 17][C + 12] = '.';
        Elef1[R - 17][C + 13] = '.';
        Elef1[R - 17][C + 14] = '.';
        Elef1[R - 17][C + 15] = '.';
        Elef1[R - 17][C + 16] = '.';
        Elef1[R - 17][C + 17] = '-';
        Elef1[R - 17][C + 18] = '/';
        Elef1[R - 17][C + 20] = '.';
        Elef1[R - 17][C + 26] = '|';
        Elef1[R - 17][C + 33] = '\\';
        Elef1[R - 16][C + 2] = '.';
        Elef1[R - 16][C + 3] = '\'';
        Elef1[R - 16][C + 19] = ';';
        Elef1[R - 16][C + 21] = ':';
        Elef1[R - 16][C + 22] = '\'';
        Elef1[R - 16][C + 28] = '\'';
        Elef1[R - 16][C + 29] = '.';
        Elef1[R - 16][C + 32] = 'a';
        Elef1[R - 16][C + 36] = '|';
        Elef1[R - 15][C + 1] = '/';
        Elef1[R - 15][C + 19] = '|';
        Elef1[R - 15][C + 21] = ':';
        Elef1[R - 15][C + 22] = '.';
        Elef1[R - 15][C + 30] = '\\';
        Elef1[R - 15][C + 36] = '=';
        Elef1[R - 15][C + 37] = '\\';
        Elef1[R - 14][C + 0] = ';';
        Elef1[R - 14][C + 20] = '\\';
        Elef1[R - 14][C + 21] = '\'';
        Elef1[R - 14][C + 22] = ':';
        Elef1[R - 14][C + 23] = '.';
        Elef1[R - 14][C + 30] = '/';
        Elef1[R - 14][C + 33] = ',';
        Elef1[R - 14][C + 34] = '-';
        Elef1[R - 14][C + 35] = '.';
        Elef1[R - 14][C + 36] = ';';
        Elef1[R - 14][C + 37] = '.';
        Elef1[R - 14][C + 38] = '-';
        Elef1[R - 14][C + 39] = ';';
        Elef1[R - 14][C + 40] = '`';
        Elef1[R - 13][C + 0] = '/';
        Elef1[R - 13][C + 1] = '|';
        Elef1[R - 13][C + 7] = '.';
        Elef1[R - 13][C + 22] = '\'';
        Elef1[R - 13][C + 23] = '-';
        Elef1[R - 13][C + 24] = '-';
        Elef1[R - 13][C + 25] = '.';
        Elef1[R - 13][C + 26] = '_';
        Elef1[R - 13][C + 30] = '/';
        Elef1[R - 13][C + 31] = '-';
        Elef1[R - 13][C + 32] = '.';
        Elef1[R - 13][C + 33] = '7';
        Elef1[R - 13][C + 34] = '`';
        Elef1[R - 13][C + 35] = '.';
        Elef1[R - 13][C + 36] = '_';
        Elef1[R - 13][C + 37] = '.';
        Elef1[R - 13][C + 38] = '.';
        Elef1[R - 13][C + 39] = '-';
        Elef1[R - 13][C + 40] = ';';
        Elef1[R - 13][C + 41] = '`';
        Elef1[R - 12][C + 0] = ';';
        Elef1[R - 12][C + 2] = '|';
        Elef1[R - 12][C + 10] = '\'';
        Elef1[R - 12][C + 27] = '|';
        Elef1[R - 12][C + 28] = '`';
        Elef1[R - 12][C + 29] = '-';
        Elef1[R - 12][C + 30] = '\'';
        Elef1[R - 12][C + 37] = '\\';
        Elef1[R - 12][C + 40] = '=';
        Elef1[R - 12][C + 41] = '|';
        Elef1[R - 11][C + 0] = '|';
        Elef1[R - 11][C + 1] = '/';
        Elef1[R - 11][C + 2] = '\\';
        Elef1[R - 11][C + 11] = '.';
        Elef1[R - 11][C + 15] = '-';
        Elef1[R - 11][C + 16] = '\'';
        Elef1[R - 11][C + 18] = '/';
        Elef1[R - 11][C + 24] = '/';
        Elef1[R - 11][C + 27] = ';';
        Elef1[R - 11][C + 37] = '|';
        Elef1[R - 11][C + 40] = '=';
        Elef1[R - 11][C + 41] = '/';
        Elef1[R - 10][C + 0] = '(';
        Elef1[R - 10][C + 1] = '(';
        Elef1[R - 10][C + 3] = ';';
        Elef1[R - 10][C + 4] = '.';
        Elef1[R - 10][C + 12] = ',';
        Elef1[R - 10][C + 13] = '_';
        Elef1[R - 10][C + 16] = '.';
        Elef1[R - 10][C + 17] = ':';
        Elef1[R - 10][C + 18] = '|';
        Elef1[R - 10][C + 24] = '|';
        Elef1[R - 10][C + 26] = '/';
        Elef1[R - 10][C + 32] = '/';
        Elef1[R - 10][C + 33] = '\\';
        Elef1[R - 10][C + 37] = '|';
        Elef1[R - 10][C + 39] = '=';
        Elef1[R - 10][C + 40] = '|';
        Elef1[R - 9][C + 1] = ')';
        Elef1[R - 9][C + 3] = '/';
        Elef1[R - 9][C + 5] = '`';
        Elef1[R - 9][C + 6] = '\\';
        Elef1[R - 9][C + 12] = '|';
        Elef1[R - 9][C + 14] = '"';
        Elef1[R - 9][C + 15] = '"';
        Elef1[R - 9][C + 16] = ';';
        Elef1[R - 9][C + 22] = '/';
        Elef1[R - 9][C + 24] = '|';
        Elef1[R - 9][C + 29] = '|';
        Elef1[R - 9][C + 31] = '/';
        Elef1[R - 9][C + 35] = '/';
        Elef1[R - 9][C + 37] = '=';
        Elef1[R - 9][C + 38] = '/';
        Elef1[R - 8][C + 3] = '|';
        Elef1[R - 8][C + 5] = ':';
        Elef1[R - 8][C + 6] = ':';
        Elef1[R - 8][C + 7] = '|';
        Elef1[R - 8][C + 12] = '|';
        Elef1[R - 8][C + 19] = '\\';
        Elef1[R - 8][C + 24] = '\\';
        Elef1[R - 8][C + 26] = '\\';
        Elef1[R - 8][C + 31] = '\\';
        Elef1[R - 8][C + 33] = '`';
        Elef1[R - 8][C + 34] = '-';
        Elef1[R - 8][C + 35] = '-';
        Elef1[R - 8][C + 36] = '\'';
        Elef1[R - 8][C + 38] = '=';
        Elef1[R - 8][C + 39] = '/';
        Elef1[R - 7][C + 2] = '/';
        Elef1[R - 7][C + 5] = '\'';
        Elef1[R - 7][C + 6] = '/';
        Elef1[R - 7][C + 7] = '\\';
        Elef1[R - 7][C + 12] = '/';
        Elef1[R - 7][C + 20] = ')';
        Elef1[R - 7][C + 25] = '|';
        Elef1[R - 7][C + 26] = '/';
        Elef1[R - 7][C + 32] = '-';
        Elef1[R - 7][C + 33] = '.';
        Elef1[R - 7][C + 34] = '.';
        Elef1[R - 7][C + 35] = '.';
        Elef1[R - 7][C + 36] = '-';
        Elef1[R - 6][C + 1] = '/';
        Elef1[R - 6][C + 6] = '|';
        Elef1[R - 6][C + 8] = '|';
        Elef1[R - 6][C + 11] = '`';
        Elef1[R - 6][C + 12] = '\\';
        Elef1[R - 6][C + 17] = '/';
        Elef1[R - 6][C + 18] = '-';
        Elef1[R - 6][C + 19] = '\'';
        Elef1[R - 6][C + 24] = '/';
        Elef1[R - 6][C + 25] = ';';
        Elef1[R - 5][C + 1] = '\\';
        Elef1[R - 5][C + 4] = ',';
        Elef1[R - 5][C + 5] = ',';
        Elef1[R - 5][C + 6] = '/';
        Elef1[R - 5][C + 8] = '|';
        Elef1[R - 5][C + 13] = '\\';
        Elef1[R - 5][C + 17] = 'D';
        Elef1[R - 5][C + 22] = '.';
        Elef1[R - 5][C + 23] = '\'';
        Elef1[R - 5][C + 26] = '\\';
        Elef1[R - 4][C + 2] = '"';
        Elef1[R - 4][C + 3] = '"';
        Elef1[R - 4][C + 7] = '\\';
        Elef1[R - 4][C + 10] = 'n';
        Elef1[R - 4][C + 11] = 'n';
        Elef1[R - 4][C + 12] = 'h';
        Elef1[R - 4][C + 15] = 'D';
        Elef1[R - 4][C + 16] = '_';
        Elef1[R - 4][C + 17] = '.';
        Elef1[R - 4][C + 18] = '-';
        Elef1[R - 4][C + 19] = '\'';
        Elef1[R - 4][C + 20] = 'L';
        Elef1[R - 4][C + 21] = '_';
        Elef1[R - 4][C + 22] = '_';
        Elef1[R - 4][C + 23] = 'n';
        Elef1[R - 4][C + 24] = 'n';
        Elef1[R - 4][C + 25] = 'h';
    }
    else
    {
        Elef1[R - 19][C + 0] = '.';
        Elef1[R - 19][C + 1] = '\'';
        Elef1[R - 19][C + 2] = '`';
        Elef1[R - 19][C + 4] = '\'';
        Elef1[R - 19][C + 5] = '.';
        Elef1[R - 18][C + 7] = ',';
        Elef1[R - 18][C + 8] = '-';
        Elef1[R - 18][C + 9] = '"';
        Elef1[R - 18][C + 10] = '\'';
        Elef1[R - 18][C + 11] = '`';
        Elef1[R - 18][C + 13] = '/';
        Elef1[R - 18][C + 20] = '\\';
        Elef1[R - 17][C + 8] = '/';
        Elef1[R - 17][C + 15] = '|';
        Elef1[R - 17][C + 21] = '.';
        Elef1[R - 17][C + 23] = '\\';
        Elef1[R - 17][C + 24] = '-';
        Elef1[R - 17][C + 25] = '.';
        Elef1[R - 17][C + 26] = '.';
        Elef1[R - 17][C + 27] = '.';
        Elef1[R - 17][C + 28] = '.';
        Elef1[R - 17][C + 29] = '.';
        Elef1[R - 17][C + 30] = '-';
        Elef1[R - 17][C + 31] = '-';
        Elef1[R - 17][C + 32] = '\'';
        Elef1[R - 17][C + 33] = '\'';
        Elef1[R - 17][C + 34] = '\'';
        Elef1[R - 17][C + 35] = '\'';
        Elef1[R - 17][C + 36] = '-';
        Elef1[R - 17][C + 37] = '.';
        Elef1[R - 16][C + 5] = '|';
        Elef1[R - 16][C + 9] = 'a';
        Elef1[R - 16][C + 12] = '.';
        Elef1[R - 16][C + 13] = '\'';
        Elef1[R - 16][C + 19] = '\'';
        Elef1[R - 16][C + 20] = ':';
        Elef1[R - 16][C + 22] = ';';
        Elef1[R - 16][C + 38] = '\'';
        Elef1[R - 16][C + 39] = '.';
        Elef1[R - 15][C + 4] = '/';
        Elef1[R - 15][C + 5] = '=';
        Elef1[R - 15][C + 11] = '/';
        Elef1[R - 15][C + 19] = '.';
        Elef1[R - 15][C + 20] = ':';
        Elef1[R - 15][C + 22] = '|';
        Elef1[R - 15][C + 40] = '\\';
        Elef1[R - 14][C + 1] = '`';
        Elef1[R - 14][C + 2] = ';';
        Elef1[R - 14][C + 3] = '-';
        Elef1[R - 14][C + 4] = '.';
        Elef1[R - 14][C + 5] = ';';
        Elef1[R - 14][C + 6] = '.';
        Elef1[R - 14][C + 7] = '-';
        Elef1[R - 14][C + 8] = ',';
        Elef1[R - 14][C + 11] = '\\';
        Elef1[R - 14][C + 18] = '.';
        Elef1[R - 14][C + 19] = ':';
        Elef1[R - 14][C + 20] = '\'';
        Elef1[R - 14][C + 21] = '/';
        Elef1[R - 14][C + 41] = ';';
        Elef1[R - 13][C + 0] = '`';
        Elef1[R - 13][C + 1] = ';';
        Elef1[R - 13][C + 2] = '-';
        Elef1[R - 13][C + 3] = '.';
        Elef1[R - 13][C + 4] = '.';
        Elef1[R - 13][C + 5] = '_';
        Elef1[R - 13][C + 6] = '.';
        Elef1[R - 13][C + 7] = '`';
        Elef1[R - 13][C + 8] = '7';
        Elef1[R - 13][C + 9] = '.';
        Elef1[R - 13][C + 10] = '-';
        Elef1[R - 13][C + 11] = '\\';
        Elef1[R - 13][C + 15] = '_';
        Elef1[R - 13][C + 16] = '.';
        Elef1[R - 13][C + 17] = '-';
        Elef1[R - 13][C + 18] = '-';
        Elef1[R - 13][C + 19] = '\'';
        Elef1[R - 13][C + 34] = '.';
        Elef1[R - 13][C + 40] = '|';
        Elef1[R - 13][C + 41] = '\\';
        Elef1[R - 12][C + 0] = '|';
        Elef1[R - 12][C + 1] = '=';
        Elef1[R - 12][C + 4] = '/';
        Elef1[R - 12][C + 11] = '\'';
        Elef1[R - 12][C + 12] = '-';
        Elef1[R - 12][C + 13] = '`';
        Elef1[R - 12][C + 14] = '|';
        Elef1[R - 12][C + 31] = '\'';
        Elef1[R - 12][C + 39] = '|';
        Elef1[R - 12][C + 41] = ';';
        Elef1[R - 11][C + 0] = '\\';
        Elef1[R - 11][C + 1] = '=';
        Elef1[R - 11][C + 4] = '|';
        Elef1[R - 11][C + 14] = ';';
        Elef1[R - 11][C + 17] = '\\';
        Elef1[R - 11][C + 23] = '\\';
        Elef1[R - 11][C + 25] = '\'';
        Elef1[R - 11][C + 26] = '-';
        Elef1[R - 11][C + 30] = '.';
        Elef1[R - 11][C + 39] = '/';
        Elef1[R - 11][C + 40] = '\\';
        Elef1[R - 11][C + 41] = '|';
        Elef1[R - 10][C + 1] = '|';
        Elef1[R - 10][C + 2] = '=';
        Elef1[R - 10][C + 4] = '|';
        Elef1[R - 10][C + 8] = '/';
        Elef1[R - 10][C + 9] = '\\';
        Elef1[R - 10][C + 15] = '\\';
        Elef1[R - 10][C + 17] = '|';
        Elef1[R - 10][C + 23] = '|';
        Elef1[R - 10][C + 24] = ':';
        Elef1[R - 10][C + 25] = '.';
        Elef1[R - 10][C + 28] = '_';
        Elef1[R - 10][C + 29] = ',';
        Elef1[R - 10][C + 37] = '.';
        Elef1[R - 10][C + 38] = ';';
        Elef1[R - 10][C + 40] = ')';
        Elef1[R - 10][C + 41] = ')';
        Elef1[R - 9][C + 3] = '\\';
        Elef1[R - 9][C + 4] = '=';
        Elef1[R - 9][C + 6] = '\\';
        Elef1[R - 9][C + 10] = '\\';
        Elef1[R - 9][C + 12] = '|';
        Elef1[R - 9][C + 17] = '|';
        Elef1[R - 9][C + 19] = '\\';
        Elef1[R - 9][C + 25] = ';';
        Elef1[R - 9][C + 26] = '"';
        Elef1[R - 9][C + 27] = '"';
        Elef1[R - 9][C + 29] = '|';
        Elef1[R - 9][C + 35] = '/';
        Elef1[R - 9][C + 36] = '`';
        Elef1[R - 9][C + 38] = '\\';
        Elef1[R - 9][C + 40] = '(';
        Elef1[R - 8][C + 2] = '\\';
        Elef1[R - 8][C + 3] = '=';
        Elef1[R - 8][C + 5] = '\'';
        Elef1[R - 8][C + 6] = '-';
        Elef1[R - 8][C + 7] = '-';
        Elef1[R - 8][C + 8] = '`';
        Elef1[R - 8][C + 10] = '/';
        Elef1[R - 8][C + 15] = '/';
        Elef1[R - 8][C + 17] = '/';
        Elef1[R - 8][C + 22] = '/';
        Elef1[R - 8][C + 29] = '|';
        Elef1[R - 8][C + 34] = '|';
        Elef1[R - 8][C + 35] = ':';
        Elef1[R - 8][C + 36] = ':';
        Elef1[R - 8][C + 38] = '|';
        Elef1[R - 7][C + 5] = '-';
        Elef1[R - 7][C + 6] = '.';
        Elef1[R - 7][C + 7] = '.';
        Elef1[R - 7][C + 8] = '.';
        Elef1[R - 7][C + 9] = '-';
        Elef1[R - 7][C + 15] = '\\';
        Elef1[R - 7][C + 16] = '|';
        Elef1[R - 7][C + 21] = '(';
        Elef1[R - 7][C + 29] = '\\';
        Elef1[R - 7][C + 34] = '/';
        Elef1[R - 7][C + 35] = '\\';
        Elef1[R - 7][C + 36] = '\'';
        Elef1[R - 7][C + 39] = '\\';
        Elef1[R - 6][C + 16] = ';';
        Elef1[R - 6][C + 17] = '\\';
        Elef1[R - 6][C + 22] = '\'';
        Elef1[R - 6][C + 23] = '-';
        Elef1[R - 6][C + 24] = '\\';
        Elef1[R - 6][C + 29] = '/';
        Elef1[R - 6][C + 30] = '`';
        Elef1[R - 6][C + 33] = '|';
        Elef1[R - 6][C + 35] = '|';
        Elef1[R - 6][C + 40] = '\\';
        Elef1[R - 5][C + 15] = '/';
        Elef1[R - 5][C + 18] = '\'';
        Elef1[R - 5][C + 19] = '.';
        Elef1[R - 5][C + 24] = 'D';
        Elef1[R - 5][C + 28] = '/';
        Elef1[R - 5][C + 33] = '|';
        Elef1[R - 5][C + 35] = '\\';
        Elef1[R - 5][C + 36] = ',';
        Elef1[R - 5][C + 37] = ',';
        Elef1[R - 5][C + 40] = '/';
        Elef1[R - 4][C + 16] = 'h';
        Elef1[R - 4][C + 17] = 'n';
        Elef1[R - 4][C + 18] = 'n';
        Elef1[R - 4][C + 19] = '_';
        Elef1[R - 4][C + 20] = '_';
        Elef1[R - 4][C + 21] = 'L';
        Elef1[R - 4][C + 22] = '\'';
        Elef1[R - 4][C + 23] = '-';
        Elef1[R - 4][C + 24] = '.';
        Elef1[R - 4][C + 25] = '_';
        Elef1[R - 4][C + 26] = 'D';
        Elef1[R - 4][C + 29] = 'h';
        Elef1[R - 4][C + 30] = 'n';
        Elef1[R - 4][C + 31] = 'n';
        Elef1[R - 4][C + 34] = '/';
        Elef1[R - 4][C + 38] = '"';
        Elef1[R - 4][C + 39] = '"';
    }
}
void DrawFox(char FOX[][mapC], int R, int C, int dir)
{
    FOX[R - 29][C + 0] = ',';
    FOX[R - 29][C + 1] = '-';
    FOX[R - 29][C + 2] = ',';
    FOX[R - 28][C + 8] = '/';
    FOX[R - 28][C + 10] = '~';
    FOX[R - 28][C + 11] = ';';
    FOX[R - 28][C + 12] = '=';
    FOX[R - 28][C + 13] = '-';
    FOX[R - 28][C + 14] = '.';
    FOX[R - 27][C + 6] = '.';
    FOX[R - 27][C + 7] = ';';
    FOX[R - 27][C + 13] = '\'';
    FOX[R - 27][C + 17] = '~';
    FOX[R - 27][C + 18] = '-';
    FOX[R - 27][C + 19] = '_';
    FOX[R - 26][C + 2] = '.';
    FOX[R - 26][C + 3] = '-';
    FOX[R - 26][C + 4] = '`';
    FOX[R - 26][C + 5] = '~';
    FOX[R - 26][C + 6] = '-';
    FOX[R - 26][C + 7] = '~';
    FOX[R - 26][C + 8] = '-';
    FOX[R - 26][C + 9] = '.';
    FOX[R - 26][C + 13] = '\'';
    FOX[R - 26][C + 19] = '~';
    FOX[R - 26][C + 20] = '-';
    FOX[R - 26][C + 21] = '.';
    FOX[R - 25][C + 0] = '8';
    FOX[R - 25][C + 1] = '8';
    FOX[R - 25][C + 2] = '_';
    FOX[R - 25][C + 3] = '.';
    FOX[R - 25][C + 4] = '-';
    FOX[R - 25][C + 5] = '-';
    FOX[R - 25][C + 19] = '.';
    FOX[R - 25][C + 20] = ':';
    FOX[R - 25][C + 21] = '-';
    FOX[R - 25][C + 22] = '-';
    FOX[R - 25][C + 23] = '.';
    FOX[R - 24][C + 1] = '~';
    FOX[R - 24][C + 2] = '-';
    FOX[R - 24][C + 3] = '-';
    FOX[R - 24][C + 4] = '-';
    FOX[R - 24][C + 5] = '-';
    FOX[R - 24][C + 6] = '-';
    FOX[R - 24][C + 7] = '-';
    FOX[R - 24][C + 8] = '-';
    FOX[R - 24][C + 9] = '.';
    FOX[R - 24][C + 10] = '.';
    FOX[R - 24][C + 11] = '_';
    FOX[R - 24][C + 20] = '.';
    FOX[R - 24][C + 23] = '.';
    FOX[R - 24][C + 25] = '\'';
    FOX[R - 24][C + 26] = '.';
    FOX[R - 24][C + 28] = '.';
    FOX[R - 24][C + 29] = '-';
    FOX[R - 24][C + 30] = '-';
    FOX[R - 24][C + 31] = '.';
    FOX[R - 24][C + 32] = '.';
    FOX[R - 24][C + 33] = '.';
    FOX[R - 24][C + 34] = '.';
    FOX[R - 24][C + 35] = '.';
    FOX[R - 24][C + 36] = '.';
    FOX[R - 24][C + 37] = '.';
    FOX[R - 24][C + 38] = '.';
    FOX[R - 24][C + 39] = '.';
    FOX[R - 24][C + 40] = '_';
    FOX[R - 24][C + 41] = '_';
    FOX[R - 24][C + 42] = '_';
    FOX[R - 24][C + 43] = '_';
    FOX[R - 23][C + 13] = '\'';
    FOX[R - 23][C + 14] = ',';
    FOX[R - 23][C + 28] = '\'';
    FOX[R - 23][C + 29] = '.';
    FOX[R - 23][C + 31] = '\'';
    FOX[R - 23][C + 32] = '.';
    FOX[R - 23][C + 48] = '~';
    FOX[R - 23][C + 49] = '~';
    FOX[R - 23][C + 50] = '~';
    FOX[R - 23][C + 51] = '~';
    FOX[R - 23][C + 52] = '-';
    FOX[R - 23][C + 53] = '-';
    FOX[R - 23][C + 54] = '.';
    FOX[R - 23][C + 55] = '.';
    FOX[R - 23][C + 56] = '_';
    FOX[R - 22][C + 15] = '\'';
    FOX[R - 22][C + 16] = ',';
    FOX[R - 22][C + 18] = '`';
    FOX[R - 22][C + 24] = '.';
    FOX[R - 22][C + 32] = '.';
    FOX[R - 22][C + 57] = '~';
    FOX[R - 22][C + 58] = '-';
    FOX[R - 22][C + 59] = '.';
    FOX[R - 22][C + 60] = '_';
    FOX[R - 21][C + 17] = '/';
    FOX[R - 21][C + 18] = '.';
    FOX[R - 21][C + 23] = '.';
    FOX[R - 21][C + 24] = ':';
    FOX[R - 21][C + 61] = '\'';
    FOX[R - 21][C + 62] = '.';
    FOX[R - 20][C + 18] = '\'';
    FOX[R - 20][C + 19] = ',';
    FOX[R - 20][C + 23] = '.';
    FOX[R - 20][C + 24] = ':';
    FOX[R - 20][C + 25] = ':';
    FOX[R - 20][C + 45] = '`';
    FOX[R - 20][C + 56] = '/';
    FOX[R - 20][C + 57] = ',';
    FOX[R - 20][C + 63] = ':';
    FOX[R - 20][C + 64] = '.';
    FOX[R - 19][C + 20] = '\'';
    FOX[R - 19][C + 21] = '-';
    FOX[R - 19][C + 22] = ',';
    FOX[R - 19][C + 24] = '.';
    FOX[R - 19][C + 25] = ':';
    FOX[R - 19][C + 26] = ':';
    FOX[R - 19][C + 43] = '.';
    FOX[R - 19][C + 44] = ';';
    FOX[R - 19][C + 57] = '(';
    FOX[R - 19][C + 58] = ',';
    FOX[R - 19][C + 64] = '\'';
    FOX[R - 19][C + 65] = ':';
    FOX[R - 19][C + 66] = '.';
    FOX[R - 18][C + 23] = '/';
    FOX[R - 18][C + 24] = 'o';
    FOX[R - 18][C + 25] = '.';
    FOX[R - 18][C + 26] = ':';
    FOX[R - 18][C + 27] = '/';
    FOX[R - 18][C + 28] = '_';
    FOX[R - 18][C + 30] = '.';
    FOX[R - 18][C + 31] = '.';
    FOX[R - 18][C + 32] = '.';
    FOX[R - 18][C + 33] = '.';
    FOX[R - 18][C + 34] = '_';
    FOX[R - 18][C + 35] = '.';
    FOX[R - 18][C + 36] = ':';
    FOX[R - 18][C + 37] = ':';
    FOX[R - 18][C + 38] = ':';
    FOX[R - 18][C + 39] = '/';
    FOX[R - 18][C + 41] = '.';
    FOX[R - 18][C + 43] = '.';
    FOX[R - 18][C + 49] = '.';
    FOX[R - 18][C + 50] = '`';
    FOX[R - 18][C + 51] = '.';
    FOX[R - 18][C + 52] = '\'';
    FOX[R - 18][C + 53] = '/';
    FOX[R - 18][C + 54] = '.';
    FOX[R - 18][C + 60] = '\'';
    FOX[R - 18][C + 61] = '.';
    FOX[R - 17][C + 23] = '|';
    FOX[R - 17][C + 24] = '8';
    FOX[R - 17][C + 25] = '8';
    FOX[R - 17][C + 26] = '?';
    FOX[R - 17][C + 27] = ';';
    FOX[R - 17][C + 28] = '8';
    FOX[R - 17][C + 29] = '8';
    FOX[R - 17][C + 30] = '`';
    FOX[R - 17][C + 46] = '\'';
    FOX[R - 17][C + 47] = ',';
    FOX[R - 17][C + 48] = '.';
    FOX[R - 17][C + 49] = '_';
    FOX[R - 17][C + 51] = '.';
    FOX[R - 17][C + 54] = ')';
    FOX[R - 17][C + 55] = '.';
    FOX[R - 17][C + 57] = '.';
    FOX[R - 17][C + 59] = '.';
    FOX[R - 17][C + 60] = '\'';
    FOX[R - 17][C + 61] = '/';
    FOX[R - 17][C + 62] = '.';
    FOX[R - 17][C + 68] = '/';
    FOX[R - 16][C + 23] = 'b';
    FOX[R - 16][C + 24] = '8';
    FOX[R - 16][C + 25] = '?';
    FOX[R - 16][C + 27] = 'P';
    FOX[R - 16][C + 28] = '8';
    FOX[R - 16][C + 29] = '8';
    FOX[R - 16][C + 48] = '\'';
    FOX[R - 16][C + 49] = 'P';
    FOX[R - 16][C + 50] = '8';
    FOX[R - 16][C + 51] = 'o';
    FOX[R - 16][C + 52] = '.';
    FOX[R - 16][C + 53] = '/';
    FOX[R - 16][C + 55] = '~';
    FOX[R - 16][C + 56] = '-';
    FOX[R - 16][C + 57] = ',';
    FOX[R - 16][C + 58] = '.';
    FOX[R - 16][C + 59] = '\'';
    FOX[R - 16][C + 60] = '/';
    FOX[R - 16][C + 61] = ',';
    FOX[R - 16][C + 62] = '.';
    FOX[R - 16][C + 64] = '.';
    FOX[R - 16][C + 67] = '\'';
    FOX[R - 16][C + 68] = ',';
    FOX[R - 15][C + 22] = '|';
    FOX[R - 15][C + 23] = '8';
    FOX[R - 15][C + 24] = '8';
    FOX[R - 15][C + 27] = '\'';
    FOX[R - 15][C + 28] = '8';
    FOX[R - 15][C + 29] = '8';
    FOX[R - 15][C + 50] = '\'';
    FOX[R - 15][C + 51] = 'P';
    FOX[R - 15][C + 52] = '8';
    FOX[R - 15][C + 53] = '8';
    FOX[R - 15][C + 54] = '8';
    FOX[R - 15][C + 55] = 'd';
    FOX[R - 15][C + 60] = '~';
    FOX[R - 15][C + 61] = '-';
    FOX[R - 15][C + 62] = ',';
    FOX[R - 15][C + 63] = '\'';
    FOX[R - 15][C + 64] = '/';
    FOX[R - 15][C + 65] = ',';
    FOX[R - 15][C + 66] = '.';
    FOX[R - 15][C + 68] = '.';
    FOX[R - 15][C + 70] = '\'';
    FOX[R - 15][C + 71] = '\'';
    FOX[R - 15][C + 72] = ',';
    FOX[R - 15][C + 73] = '_';
    FOX[R - 14][C + 15] = '_';
    FOX[R - 14][C + 16] = '.';
    FOX[R - 14][C + 17] = '.';
    FOX[R - 14][C + 18] = '-';
    FOX[R - 14][C + 19] = '-';
    FOX[R - 14][C + 20] = '.';
    FOX[R - 14][C + 21] = 'b';
    FOX[R - 14][C + 22] = '8';
    FOX[R - 14][C + 23] = '\'';
    FOX[R - 14][C + 24] = '-';
    FOX[R - 14][C + 25] = '-';
    FOX[R - 14][C + 26] = '.';
    FOX[R - 14][C + 27] = '8';
    FOX[R - 14][C + 28] = '8';
    FOX[R - 14][C + 30] = '-';
    FOX[R - 14][C + 31] = '-';
    FOX[R - 14][C + 32] = '-';
    FOX[R - 14][C + 33] = '.';
    FOX[R - 14][C + 34] = '.';
    FOX[R - 14][C + 49] = 'b';
    FOX[R - 14][C + 50] = '8';
    FOX[R - 14][C + 51] = '8';
    FOX[R - 14][C + 52] = '?';
    FOX[R - 14][C + 61] = '\'';
    FOX[R - 14][C + 62] = 'P';
    FOX[R - 14][C + 63] = 'o';
    FOX[R - 14][C + 64] = ':';
    FOX[R - 14][C + 65] = ',';
    FOX[R - 14][C + 66] = '.';
    FOX[R - 14][C + 68] = '.';
    FOX[R - 14][C + 71] = '~';
    FOX[R - 14][C + 72] = '\'';
    FOX[R - 14][C + 73] = '.';
    FOX[R - 14][C + 74] = '_';
    FOX[R - 13][C + 3] = '.';
    FOX[R - 13][C + 4] = '_';
    FOX[R - 13][C + 6] = 'l';
    FOX[R - 13][C + 7] = 'a';
    FOX[R - 13][C + 8] = 'e';
    FOX[R - 13][C + 9] = 'S';
    FOX[R - 13][C + 11] = '.';
    FOX[R - 13][C + 12] = '-';
    FOX[R - 13][C + 13] = '~';
    FOX[R - 13][C + 20] = '~';
    FOX[R - 13][C + 21] = '`';
    FOX[R - 13][C + 25] = '~';
    FOX[R - 13][C + 26] = '~';
    FOX[R - 13][C + 27] = '`';
    FOX[R - 13][C + 32] = '.';
    FOX[R - 13][C + 34] = '-';
    FOX[R - 13][C + 35] = '=';
    FOX[R - 13][C + 36] = '.';
    FOX[R - 13][C + 37] = '.';
    FOX[R - 13][C + 38] = '.';
    FOX[R - 13][C + 39] = '.';
    FOX[R - 13][C + 40] = '.';
    FOX[R - 13][C + 41] = '.';
    FOX[R - 13][C + 42] = '.';
    FOX[R - 13][C + 44] = 'o';
    FOX[R - 13][C + 45] = '8';
    FOX[R - 13][C + 46] = '8';
    FOX[R - 13][C + 47] = '.';
    FOX[R - 13][C + 48] = '-';
    FOX[R - 13][C + 49] = '-';
    FOX[R - 13][C + 50] = '-';
    FOX[R - 13][C + 51] = '-';
    FOX[R - 13][C + 52] = '-';
    FOX[R - 13][C + 53] = '-';
    FOX[R - 13][C + 54] = ',';
    FOX[R - 13][C + 55] = '_';
    FOX[R - 13][C + 56] = '_';
    FOX[R - 13][C + 58] = 'o';
    FOX[R - 13][C + 59] = '8';
    FOX[R - 13][C + 60] = '8';
    FOX[R - 13][C + 62] = '\'';
    FOX[R - 13][C + 63] = '.';
    FOX[R - 13][C + 64] = '.';
    FOX[R - 13][C + 65] = '.';
    FOX[R - 13][C + 71] = ':';
    FOX[R - 12][C + 14] = '-';
    FOX[R - 12][C + 18] = '-';
    FOX[R - 12][C + 26] = '-';
    FOX[R - 12][C + 31] = '-';
    FOX[R - 12][C + 32] = '~';
    FOX[R - 12][C + 49] = '~';
    FOX[R - 12][C + 50] = '~';
    FOX[R - 12][C + 51] = '~';
    FOX[R - 12][C + 64] = '~';
    FOX[R - 12][C + 65] = '~';
    FOX[R - 12][C + 70] = '\'';
    FOX[R - 12][C + 71] = '=';
    FOX[R - 12][C + 72] = ':';
    FOX[R - 12][C + 73] = ';';
    FOX[R - 12][C + 74] = ';';
    FOX[R - 12][C + 75] = ';';
    FOX[R - 12][C + 76] = '.';
    FOX[R - 12][C + 77] = '`';
}
void DrawSpider(char spider[][mapC], int R, int C, int dir)
{

    spider[R - 29][C + 0] = '(';
    spider[R - 28][C + 16] = ')';
    spider[R - 27][C + 15] = '(';
    spider[R - 26][C + 9] = '/';
    spider[R - 26][C + 10] = '\\';
    spider[R - 26][C + 13] = '.';
    spider[R - 26][C + 14] = '-';
    spider[R - 26][C + 15] = '"';
    spider[R - 26][C + 16] = '"';
    spider[R - 26][C + 17] = '"';
    spider[R - 26][C + 18] = '-';
    spider[R - 26][C + 19] = '.';
    spider[R - 26][C + 22] = '/';
    spider[R - 26][C + 23] = '\\';
    spider[R - 25][C + 8] = '/';
    spider[R - 25][C + 9] = '/';
    spider[R - 25][C + 10] = '\\';
    spider[R - 25][C + 11] = '\\';
    spider[R - 25][C + 12] = '/';
    spider[R - 25][C + 15] = ',';
    spider[R - 25][C + 16] = ',';
    spider[R - 25][C + 17] = ',';
    spider[R - 25][C + 20] = '\\';
    spider[R - 25][C + 21] = '/';
    spider[R - 25][C + 22] = '/';
    spider[R - 25][C + 23] = '\\';
    spider[R - 25][C + 24] = '\\';
    spider[R - 24][C + 8] = '|';
    spider[R - 24][C + 9] = '/';
    spider[R - 24][C + 10] = '\\';
    spider[R - 24][C + 11] = '|';
    spider[R - 24][C + 13] = ',';
    spider[R - 24][C + 14] = ';';
    spider[R - 24][C + 15] = ';';
    spider[R - 24][C + 16] = ';';
    spider[R - 24][C + 17] = ';';
    spider[R - 24][C + 18] = ';';
    spider[R - 24][C + 19] = ',';
    spider[R - 24][C + 21] = '|';
    spider[R - 24][C + 22] = '/';
    spider[R - 24][C + 23] = '\\';
    spider[R - 24][C + 24] = '|';
    spider[R - 23][C + 8] = '/';
    spider[R - 23][C + 9] = '/';
    spider[R - 23][C + 10] = '\\';
    spider[R - 23][C + 11] = '\\';
    spider[R - 23][C + 12] = '\\';
    spider[R - 23][C + 13] = ';';
    spider[R - 23][C + 14] = '-';
    spider[R - 23][C + 15] = '"';
    spider[R - 23][C + 16] = '"';
    spider[R - 23][C + 17] = '"';
    spider[R - 23][C + 18] = '-';
    spider[R - 23][C + 19] = ';';
    spider[R - 23][C + 20] = '/';
    spider[R - 23][C + 21] = '/';
    spider[R - 23][C + 22] = '/';
    spider[R - 23][C + 23] = '\\';
    spider[R - 23][C + 24] = '\\';
    spider[R - 22][C + 7] = '/';
    spider[R - 22][C + 8] = '/';
    spider[R - 22][C + 11] = '\\';
    spider[R - 22][C + 12] = '/';
    spider[R - 22][C + 16] = '.';
    spider[R - 22][C + 20] = '\\';
    spider[R - 22][C + 21] = '/';
    spider[R - 22][C + 24] = '\\';
    spider[R - 22][C + 25] = '\\';
    spider[R - 21][C + 6] = '(';
    spider[R - 21][C + 7] = '|';
    spider[R - 21][C + 9] = ',';
    spider[R - 21][C + 10] = '-';
    spider[R - 21][C + 11] = '|';
    spider[R - 21][C + 13] = '\\';
    spider[R - 21][C + 15] = '|';
    spider[R - 21][C + 17] = '/';
    spider[R - 21][C + 19] = '|';
    spider[R - 21][C + 20] = '-';
    spider[R - 21][C + 21] = ',';
    spider[R - 21][C + 23] = '|';
    spider[R - 21][C + 24] = ')';
    spider[R - 20][C + 8] = '/';
    spider[R - 20][C + 9] = '/';
    spider[R - 20][C + 10] = '_';
    spider[R - 20][C + 11] = '_';
    spider[R - 20][C + 12] = '\\';
    spider[R - 20][C + 13] = '.';
    spider[R - 20][C + 14] = '-';
    spider[R - 20][C + 15] = '.';
    spider[R - 20][C + 16] = '-';
    spider[R - 20][C + 17] = '.';
    spider[R - 20][C + 18] = '/';
    spider[R - 20][C + 19] = '_';
    spider[R - 20][C + 20] = '_';
    spider[R - 20][C + 21] = '\\';
    spider[R - 20][C + 22] = '\\';
    spider[R - 19][C + 7] = '/';
    spider[R - 19][C + 8] = '/';
    spider[R - 19][C + 10] = '/';
    spider[R - 19][C + 11] = '.';
    spider[R - 19][C + 12] = '-';
    spider[R - 19][C + 13] = '(';
    spider[R - 19][C + 14] = '(';
    spider[R - 19][C + 15] = ')';
    spider[R - 19][C + 17] = '(';
    spider[R - 19][C + 18] = ')';
    spider[R - 19][C + 19] = ')';
    spider[R - 19][C + 20] = '-';
    spider[R - 19][C + 21] = '.';
    spider[R - 19][C + 22] = '\\';
    spider[R - 19][C + 24] = '\\';
    spider[R - 19][C + 25] = '\\';
    spider[R - 18][C + 6] = '(';
    spider[R - 18][C + 7] = '\\';
    spider[R - 18][C + 9] = '|';
    spider[R - 18][C + 10] = ')';
    spider[R - 18][C + 14] = '\'';
    spider[R - 18][C + 15] = '-';
    spider[R - 18][C + 16] = '-';
    spider[R - 18][C + 17] = '-';
    spider[R - 18][C + 18] = '\'';
    spider[R - 18][C + 22] = '(';
    spider[R - 18][C + 23] = '|';
    spider[R - 18][C + 25] = '/';
    spider[R - 18][C + 26] = ')';
    spider[R - 17][C + 7] = '`';
    spider[R - 17][C + 9] = '(';
    spider[R - 17][C + 10] = '|';
    spider[R - 17][C + 22] = '|';
    spider[R - 17][C + 23] = ')';
    spider[R - 17][C + 25] = '`';
    spider[R - 16][C + 1] = 'j';
    spider[R - 16][C + 2] = 'g';
    spider[R - 16][C + 3] = 's';
    spider[R - 16][C + 9] = '\\';
    spider[R - 16][C + 10] = ')';
    spider[R - 16][C + 22] = '(';
    spider[R - 16][C + 23] = '/';



}
void DrawHeron(char heron[][mapC], int R, int C, int dir)
{
    if (dir == 1)
    {

        heron[R - 28][C + 34] = '_';
        heron[R - 28][C + 35] = '.';
        heron[R - 28][C + 36] = ':';
        heron[R - 28][C + 37] = ':';
        heron[R - 28][C + 38] = ':';
        heron[R - 28][C + 39] = ':';
        heron[R - 28][C + 40] = ':';
        heron[R - 28][C + 41] = ':';
        heron[R - 28][C + 42] = ':';
        heron[R - 28][C + 43] = ':';
        heron[R - 28][C + 44] = ':';
        heron[R - 28][C + 45] = ':';
        heron[R - 28][C + 46] = ':';
        heron[R - 28][C + 47] = ':';
        heron[R - 28][C + 48] = '-';
        heron[R - 28][C + 49] = '.';
        heron[R - 27][C + 30] = '_';
        heron[R - 27][C + 31] = '.';
        heron[R - 27][C + 32] = '-';
        heron[R - 27][C + 33] = ':';
        heron[R - 27][C + 34] = ':';
        heron[R - 27][C + 35] = ':';
        heron[R - 27][C + 36] = ':';
        heron[R - 27][C + 37] = ':';
        heron[R - 27][C + 38] = '=';
        heron[R - 27][C + 39] = '\'';
        heron[R - 27][C + 40] = '=';
        heron[R - 27][C + 41] = ':';
        heron[R - 27][C + 42] = ':';
        heron[R - 27][C + 43] = '=';
        heron[R - 27][C + 44] = '.';
        heron[R - 27][C + 46] = '_';
        heron[R - 27][C + 50] = '`';
        heron[R - 27][C + 51] = '.';
        heron[R - 26][C + 26] = '.';
        heron[R - 26][C + 27] = '-';
        heron[R - 26][C + 28] = '\'';
        heron[R - 26][C + 29] = '.';
        heron[R - 26][C + 30] = ':';
        heron[R - 26][C + 31] = '\'';
        heron[R - 26][C + 42] = '"';
        heron[R - 26][C + 43] = '"';
        heron[R - 26][C + 44] = '(';
        heron[R - 26][C + 45] = '@';
        heron[R - 26][C + 46] = ')';
        heron[R - 26][C + 47] = '`';
        heron[R - 26][C + 48] = '"';
        heron[R - 26][C + 49] = '-';
        heron[R - 26][C + 51] = '`';
        heron[R - 26][C + 52] = '-';
        heron[R - 26][C + 53] = '-';
        heron[R - 26][C + 54] = '-';
        heron[R - 26][C + 55] = '-';
        heron[R - 26][C + 56] = '-';
        heron[R - 26][C + 57] = '.';
        heron[R - 26][C + 58] = '.';
        heron[R - 26][C + 59] = '.';
        heron[R - 26][C + 60] = '.';
        heron[R - 26][C + 61] = '_';
        heron[R - 25][C + 22] = '.';
        heron[R - 25][C + 23] = '-';
        heron[R - 25][C + 24] = '\'';
        heron[R - 25][C + 25] = '-';
        heron[R - 25][C + 26] = '\'';
        heron[R - 25][C + 27] = '.';
        heron[R - 25][C + 28] = ':';
        heron[R - 25][C + 29] = ':';
        heron[R - 25][C + 30] = ':';
        heron[R - 25][C + 31] = '.';
        heron[R - 25][C + 32] = '.';
        heron[R - 25][C + 33] = '.';
        heron[R - 25][C + 34] = '.';
        heron[R - 25][C + 47] = '`';
        heron[R - 25][C + 48] = '\'';
        heron[R - 25][C + 50] = '-';
        heron[R - 25][C + 51] = '-';
        heron[R - 25][C + 52] = '-';
        heron[R - 25][C + 53] = '-';
        heron[R - 25][C + 54] = '-';
        heron[R - 25][C + 55] = '-';
        heron[R - 25][C + 56] = '-';
        heron[R - 25][C + 57] = '-';
        heron[R - 25][C + 58] = '-';
        heron[R - 25][C + 59] = '-';
        heron[R - 25][C + 60] = '-';
        heron[R - 25][C + 61] = '_';
        heron[R - 25][C + 62] = ':';
        heron[R - 25][C + 63] = '=';
        heron[R - 24][C + 19] = '.';
        heron[R - 24][C + 20] = '-';
        heron[R - 24][C + 21] = '\'';
        heron[R - 24][C + 22] = '-';
        heron[R - 24][C + 23] = '\'';
        heron[R - 24][C + 24] = '\'';
        heron[R - 24][C + 25] = '.';
        heron[R - 24][C + 26] = ':';
        heron[R - 24][C + 27] = ':';
        heron[R - 24][C + 28] = ':';
        heron[R - 24][C + 29] = ':';
        heron[R - 24][C + 30] = ':';
        heron[R - 24][C + 31] = ':';
        heron[R - 24][C + 32] = ':';
        heron[R - 24][C + 33] = ':';
        heron[R - 24][C + 34] = ':';
        heron[R - 24][C + 35] = ':';
        heron[R - 24][C + 36] = '.';
        heron[R - 24][C + 37] = '_';
        heron[R - 24][C + 42] = '.';
        heron[R - 24][C + 50] = '.';
        heron[R - 24][C + 51] = '\'';
        heron[R - 24][C + 52] = '"';
        heron[R - 24][C + 53] = '"';
        heron[R - 24][C + 54] = '"';
        heron[R - 24][C + 55] = '"';
        heron[R - 24][C + 56] = '"';
        heron[R - 24][C + 57] = '"';
        heron[R - 24][C + 58] = '"';
        heron[R - 24][C + 59] = '"';
        heron[R - 24][C + 60] = '"';
        heron[R - 24][C + 61] = '"';
        heron[R - 23][C + 20] = '_';
        heron[R - 23][C + 21] = '.';
        heron[R - 23][C + 22] = '-';
        heron[R - 23][C + 23] = ':';
        heron[R - 23][C + 24] = ':';
        heron[R - 23][C + 25] = ':';
        heron[R - 23][C + 26] = ':';
        heron[R - 23][C + 27] = ':';
        heron[R - 23][C + 28] = ':';
        heron[R - 23][C + 29] = ':';
        heron[R - 23][C + 30] = ':';
        heron[R - 23][C + 31] = ':';
        heron[R - 23][C + 32] = ':';
        heron[R - 23][C + 33] = ':';
        heron[R - 23][C + 34] = ':';
        heron[R - 23][C + 35] = ':';
        heron[R - 23][C + 36] = ':';
        heron[R - 23][C + 37] = '\'';
        heron[R - 23][C + 38] = ')';
        heron[R - 23][C + 43] = '`';
        heron[R - 23][C + 44] = '-';
        heron[R - 23][C + 45] = '-';
        heron[R - 23][C + 47] = '-';
        heron[R - 23][C + 49] = ':';
        heron[R - 22][C + 17] = '.';
        heron[R - 22][C + 18] = '-';
        heron[R - 22][C + 19] = ':';
        heron[R - 22][C + 20] = ':';
        heron[R - 22][C + 21] = ':';
        heron[R - 22][C + 22] = ':';
        heron[R - 22][C + 23] = ':';
        heron[R - 22][C + 24] = ':';
        heron[R - 22][C + 25] = ':';
        heron[R - 22][C + 26] = ':';
        heron[R - 22][C + 27] = ':';
        heron[R - 22][C + 28] = ':';
        heron[R - 22][C + 29] = ':';
        heron[R - 22][C + 30] = ':';
        heron[R - 22][C + 31] = ':';
        heron[R - 22][C + 32] = '\'';
        heron[R - 22][C + 38] = '/';
        heron[R - 22][C + 41] = '.';
        heron[R - 22][C + 42] = '_';
        heron[R - 22][C + 43] = '.';
        heron[R - 22][C + 44] = '\'';
        heron[R - 22][C + 48] = ')';
        heron[R - 21][C + 14] = '.';
        heron[R - 21][C + 15] = '-';
        heron[R - 21][C + 16] = ':';
        heron[R - 21][C + 17] = ':';
        heron[R - 21][C + 18] = ':';
        heron[R - 21][C + 19] = ':';
        heron[R - 21][C + 20] = ':';
        heron[R - 21][C + 21] = ':';
        heron[R - 21][C + 22] = ':';
        heron[R - 21][C + 23] = ':';
        heron[R - 21][C + 24] = ':';
        heron[R - 21][C + 25] = ':';
        heron[R - 21][C + 26] = ':';
        heron[R - 21][C + 27] = ':';
        heron[R - 21][C + 28] = '\'';
        heron[R - 21][C + 33] = '_';
        heron[R - 21][C + 37] = '.';
        heron[R - 21][C + 38] = '\'';
        heron[R - 21][C + 41] = '.';
        heron[R - 21][C + 42] = '.';
        heron[R - 21][C + 43] = ':';
        heron[R - 21][C + 44] = '\'';
        heron[R - 21][C + 46] = ':';
        heron[R - 20][C + 12] = '.';
        heron[R - 20][C + 13] = ':';
        heron[R - 20][C + 14] = ':';
        heron[R - 20][C + 15] = ':';
        heron[R - 20][C + 16] = ':';
        heron[R - 20][C + 17] = ':';
        heron[R - 20][C + 18] = ':';
        heron[R - 20][C + 19] = ':';
        heron[R - 20][C + 20] = ':';
        heron[R - 20][C + 21] = ':';
        heron[R - 20][C + 22] = ':';
        heron[R - 20][C + 23] = '\'';
        heron[R - 20][C + 30] = '-';
        heron[R - 20][C + 31] = '=';
        heron[R - 20][C + 32] = '\'';
        heron[R - 20][C + 34] = '_';
        heron[R - 20][C + 35] = '.';
        heron[R - 20][C + 36] = '\'';
        heron[R - 20][C + 37] = '-';
        heron[R - 20][C + 38] = '-';
        heron[R - 20][C + 39] = '.';
        heron[R - 20][C + 42] = '.';
        heron[R - 20][C + 46] = '.';
        heron[R - 20][C + 47] = '.';
        heron[R - 20][C + 48] = '\'';
        heron[R - 19][C + 10] = '.';
        heron[R - 19][C + 11] = ':';
        heron[R - 19][C + 12] = ':';
        heron[R - 19][C + 13] = ':';
        heron[R - 19][C + 14] = ':';
        heron[R - 19][C + 15] = ':';
        heron[R - 19][C + 16] = ':';
        heron[R - 19][C + 17] = ':';
        heron[R - 19][C + 18] = '\'';
        heron[R - 19][C + 30] = '_';
        heron[R - 19][C + 31] = '.';
        heron[R - 19][C + 32] = '-';
        heron[R - 19][C + 33] = '\'';
        heron[R - 19][C + 40] = ')';
        heron[R - 19][C + 43] = ':';
        heron[R - 19][C + 44] = '-';
        heron[R - 19][C + 45] = '\'';
        heron[R - 19][C + 46] = '.';
        heron[R - 19][C + 47] = '\'';
        heron[R - 18][C + 8] = '.';
        heron[R - 18][C + 9] = ':';
        heron[R - 18][C + 10] = ':';
        heron[R - 18][C + 11] = ':';
        heron[R - 18][C + 12] = ':';
        heron[R - 18][C + 13] = '\'';
        heron[R - 18][C + 16] = '_';
        heron[R - 18][C + 17] = '_';
        heron[R - 18][C + 18] = '_';
        heron[R - 18][C + 19] = '.';
        heron[R - 18][C + 20] = '.';
        heron[R - 18][C + 21] = '=';
        heron[R - 18][C + 22] = '=';
        heron[R - 18][C + 23] = '\'';
        heron[R - 18][C + 24] = '\'';
        heron[R - 18][C + 35] = '.';
        heron[R - 18][C + 36] = '-';
        heron[R - 18][C + 40] = ':';
        heron[R - 18][C + 42] = '.';
        heron[R - 18][C + 45] = '.';
        heron[R - 18][C + 46] = '\'';
        heron[R - 17][C + 6] = '.';
        heron[R - 17][C + 7] = ':';
        heron[R - 17][C + 8] = ':';
        heron[R - 17][C + 9] = '\'';
        heron[R - 17][C + 10] = '"';
        heron[R - 17][C + 12] = '_';
        heron[R - 17][C + 13] = '.';
        heron[R - 17][C + 25] = '_';
        heron[R - 17][C + 26] = '.';
        heron[R - 17][C + 27] = '-';
        heron[R - 17][C + 29] = '_';
        heron[R - 17][C + 30] = '.';
        heron[R - 17][C + 31] = '-';
        heron[R - 17][C + 40] = '\'';
        heron[R - 17][C + 42] = '.';
        heron[R - 17][C + 43] = '-';
        heron[R - 17][C + 44] = '\'';
        heron[R - 16][C + 5] = ':';
        heron[R - 16][C + 6] = '\'';
        heron[R - 16][C + 16] = '_';
        heron[R - 16][C + 17] = '_';
        heron[R - 16][C + 18] = '.';
        heron[R - 16][C + 19] = '\'';
        heron[R - 16][C + 25] = '_';
        heron[R - 16][C + 26] = '=';
        heron[R - 16][C + 27] = '-';
        heron[R - 16][C + 28] = '\'';
        heron[R - 16][C + 33] = '_';
        heron[R - 16][C + 34] = '.';
        heron[R - 16][C + 35] = '\'';
        heron[R - 16][C + 37] = '_';
        heron[R - 16][C + 38] = '_';
        heron[R - 16][C + 39] = '\'';
        heron[R - 16][C + 41] = ':';
        heron[R - 16][C + 42] = '/';
        heron[R - 15][C + 4] = ',';
        heron[R - 15][C + 5] = '\'';
        heron[R - 15][C + 7] = '.';
        heron[R - 15][C + 8] = '=';
        heron[R - 15][C + 11] = '_';
        heron[R - 15][C + 12] = '.';
        heron[R - 15][C + 13] = '-';
        heron[R - 15][C + 14] = '=';
        heron[R - 15][C + 15] = '=';
        heron[R - 15][C + 16] = '.';
        heron[R - 15][C + 19] = '-';
        heron[R - 15][C + 20] = '=';
        heron[R - 15][C + 21] = '=';
        heron[R - 15][C + 30] = '_';
        heron[R - 15][C + 31] = '_';
        heron[R - 15][C + 32] = '.';
        heron[R - 15][C + 33] = '.';
        heron[R - 15][C + 35] = '.';
        heron[R - 15][C + 36] = '-';
        heron[R - 15][C + 37] = '\'';
        heron[R - 15][C + 38] = '.';
        heron[R - 15][C + 39] = '\'';
        heron[R - 14][C + 3] = '.';
        heron[R - 14][C + 4] = '\'';
        heron[R - 14][C + 5] = '.';
        heron[R - 14][C + 6] = '-';
        heron[R - 14][C + 7] = '.';
        heron[R - 14][C + 16] = '_';
        heron[R - 14][C + 23] = '_';
        heron[R - 14][C + 24] = '_';
        heron[R - 14][C + 25] = '.';
        heron[R - 14][C + 26] = '.';
        heron[R - 14][C + 27] = '-';
        heron[R - 14][C + 28] = '-';
        heron[R - 14][C + 29] = '.';
        heron[R - 14][C + 30] = '.';
        heron[R - 14][C + 31] = '-';
        heron[R - 14][C + 32] = '"';
        heron[R - 14][C + 33] = '.';
        heron[R - 14][C + 34] = '-';
        heron[R - 14][C + 35] = '\'';
        heron[R - 14][C + 36] = '\'';
        heron[R - 13][C + 2] = '.';
        heron[R - 13][C + 3] = '\'';
        heron[R - 13][C + 5] = '\\';
        heron[R - 13][C + 7] = '\\';
        heron[R - 13][C + 8] = '.';
        heron[R - 13][C + 9] = '=';
        heron[R - 13][C + 13] = '-';
        heron[R - 13][C + 14] = '\'';
        heron[R - 13][C + 17] = '_';
        heron[R - 13][C + 18] = '_';
        heron[R - 13][C + 19] = '.';
        heron[R - 13][C + 20] = '.';
        heron[R - 13][C + 21] = '-';
        heron[R - 13][C + 22] = '\'';
        heron[R - 13][C + 23] = '_';
        heron[R - 13][C + 24] = '.';
        heron[R - 13][C + 25] = '-';
        heron[R - 13][C + 26] = '-';
        heron[R - 13][C + 27] = '=';
        heron[R - 13][C + 28] = '=';
        heron[R - 13][C + 29] = '.';
        heron[R - 13][C + 31] = '.';
        heron[R - 13][C + 32] = '\'';
        heron[R - 13][C + 33] = '"';
        heron[R - 12][C + 1] = '.';
        heron[R - 12][C + 2] = '\'';
        heron[R - 12][C + 3] = '\\';
        heron[R - 12][C + 5] = '\\';
        heron[R - 12][C + 6] = '_';
        heron[R - 12][C + 7] = '.';
        heron[R - 12][C + 8] = '-';
        heron[R - 12][C + 9] = '=';
        heron[R - 12][C + 11] = '_';
        heron[R - 12][C + 12] = '_';
        heron[R - 12][C + 13] = '.';
        heron[R - 12][C + 14] = '.';
        heron[R - 12][C + 15] = '.';
        heron[R - 12][C + 17] = '_';
        heron[R - 12][C + 18] = '_';
        heron[R - 12][C + 19] = '.';
        heron[R - 12][C + 20] = '-';
        heron[R - 12][C + 21] = '-';
        heron[R - 12][C + 22] = '\'';
        heron[R - 12][C + 23] = '\\';
        heron[R - 12][C + 24] = '\\';
        heron[R - 12][C + 30] = '/';
        heron[R - 12][C + 32] = '/';
        heron[R - 11][C + 1] = '\\';
        heron[R - 11][C + 2] = '\\';
        heron[R - 11][C + 3] = '.';
        heron[R - 11][C + 4] = '.';
        heron[R - 11][C + 5] = '.';
        heron[R - 11][C + 6] = '.';
        heron[R - 11][C + 7] = '-';
        heron[R - 11][C + 8] = '-';
        heron[R - 11][C + 9] = '\'';
        heron[R - 11][C + 10] = '\'';
        heron[R - 11][C + 11] = '"';
        heron[R - 11][C + 12] = '\'';
        heron[R - 11][C + 20] = '\\';
        heron[R - 11][C + 21] = '\\';
        heron[R - 11][C + 25] = '(';
        heron[R - 11][C + 26] = '"';
        heron[R - 11][C + 27] = '(';
        heron[R - 10][C + 2] = '/';
        heron[R - 10][C + 3] = '.';
        heron[R - 10][C + 4] = '-';
        heron[R - 10][C + 5] = '-';
        heron[R - 10][C + 6] = '\'';
        heron[R - 10][C + 16] = 'p';
        heron[R - 10][C + 17] = 'i';
        heron[R - 10][C + 18] = 'l';
        heron[R - 10][C + 19] = 's';
        heron[R - 10][C + 24] = '\\';
        heron[R - 10][C + 25] = '\\';
        heron[R - 10][C + 26] = '.';
        heron[R - 10][C + 27] = '\'';
        heron[R - 10][C + 28] = '.';
        heron[R - 10][C + 29] = '.';
        heron[R - 9][C + 24] = '.';
        heron[R - 9][C + 25] = ':';
        heron[R - 9][C + 26] = '.';
        heron[R - 9][C + 27] = '_';
        heron[R - 9][C + 28] = '.';
        heron[R - 9][C + 29] = '\'';
        heron[R - 9][C + 32] = '.';
        heron[R - 9][C + 33] = '.';
        heron[R - 9][C + 34] = ',';
        heron[R - 9][C + 35] = '.';
        heron[R - 9][C + 41] = '_';
        heron[R - 8][C + 22] = '=';
        heron[R - 8][C + 23] = '\'';
        heron[R - 8][C + 24] = '\'';
        heron[R - 8][C + 28] = '`';
        heron[R - 8][C + 29] = ':';
        heron[R - 8][C + 30] = ',';
        heron[R - 8][C + 34] = '.';
        heron[R - 8][C + 35] = '.';
        heron[R - 8][C + 36] = '`';
        heron[R - 8][C + 37] = '.';
        heron[R - 8][C + 38] = '.';
        heron[R - 8][C + 39] = '-';
        heron[R - 8][C + 40] = ':';
        heron[R - 8][C + 41] = ':';
        heron[R - 8][C + 42] = '\'';
        heron[R - 7][C + 36] = '.';
        heron[R - 7][C + 38] = ':';
        heron[R - 7][C + 39] = '"';
        heron[R - 6][C + 36] = '.';
        heron[R - 6][C + 37] = ':';
        heron[R - 6][C + 38] = '.';
        heron[R - 6][C + 39] = '-';
        heron[R - 6][C + 40] = '.';
        heron[R - 6][C + 41] = '`';
        heron[R - 6][C + 42] = '.';
        heron[R - 5][C + 34] = '.';
        heron[R - 5][C + 35] = ':';
        heron[R - 5][C + 36] = '\'';
        heron[R - 5][C + 41] = '`';
        heron[R - 5][C + 42] = '.';
        heron[R - 5][C + 43] = ':';
        heron[R - 4][C + 43] = '\'';
    }
    else
    {

        heron[R - 28][C + 14] = '.';
        heron[R - 28][C + 15] = '-';
        heron[R - 28][C + 16] = ':';
        heron[R - 28][C + 17] = ':';
        heron[R - 28][C + 18] = ':';
        heron[R - 28][C + 19] = ':';
        heron[R - 28][C + 20] = ':';
        heron[R - 28][C + 21] = ':';
        heron[R - 28][C + 22] = ':';
        heron[R - 28][C + 23] = ':';
        heron[R - 28][C + 24] = ':';
        heron[R - 28][C + 25] = ':';
        heron[R - 28][C + 26] = ':';
        heron[R - 28][C + 27] = ':';
        heron[R - 28][C + 28] = '.';
        heron[R - 28][C + 29] = '_';
        heron[R - 27][C + 12] = '.';
        heron[R - 27][C + 13] = '`';
        heron[R - 27][C + 17] = '_';
        heron[R - 27][C + 19] = '.';
        heron[R - 27][C + 20] = '=';
        heron[R - 27][C + 21] = ':';
        heron[R - 27][C + 22] = ':';
        heron[R - 27][C + 23] = '=';
        heron[R - 27][C + 24] = '\'';
        heron[R - 27][C + 25] = '=';
        heron[R - 27][C + 26] = ':';
        heron[R - 27][C + 27] = ':';
        heron[R - 27][C + 28] = ':';
        heron[R - 27][C + 29] = ':';
        heron[R - 27][C + 30] = ':';
        heron[R - 27][C + 31] = '-';
        heron[R - 27][C + 32] = '.';
        heron[R - 27][C + 33] = '_';
        heron[R - 26][C + 2] = '_';
        heron[R - 26][C + 3] = '.';
        heron[R - 26][C + 4] = '.';
        heron[R - 26][C + 5] = '.';
        heron[R - 26][C + 6] = '.';
        heron[R - 26][C + 7] = '-';
        heron[R - 26][C + 8] = '-';
        heron[R - 26][C + 9] = '-';
        heron[R - 26][C + 10] = '-';
        heron[R - 26][C + 11] = '-';
        heron[R - 26][C + 12] = '`';
        heron[R - 26][C + 14] = '-';
        heron[R - 26][C + 15] = '"';
        heron[R - 26][C + 16] = '`';
        heron[R - 26][C + 17] = '(';
        heron[R - 26][C + 18] = '@';
        heron[R - 26][C + 19] = ')';
        heron[R - 26][C + 20] = '"';
        heron[R - 26][C + 21] = '"';
        heron[R - 26][C + 32] = '\'';
        heron[R - 26][C + 33] = ':';
        heron[R - 26][C + 34] = '.';
        heron[R - 26][C + 35] = '\'';
        heron[R - 26][C + 36] = '-';
        heron[R - 26][C + 37] = '.';
        heron[R - 25][C + 0] = '=';
        heron[R - 25][C + 1] = ':';
        heron[R - 25][C + 2] = '_';
        heron[R - 25][C + 3] = '-';
        heron[R - 25][C + 4] = '-';
        heron[R - 25][C + 5] = '-';
        heron[R - 25][C + 6] = '-';
        heron[R - 25][C + 7] = '-';
        heron[R - 25][C + 8] = '-';
        heron[R - 25][C + 9] = '-';
        heron[R - 25][C + 10] = '-';
        heron[R - 25][C + 11] = '-';
        heron[R - 25][C + 12] = '-';
        heron[R - 25][C + 13] = '-';
        heron[R - 25][C + 15] = '\'';
        heron[R - 25][C + 16] = '`';
        heron[R - 25][C + 29] = '.';
        heron[R - 25][C + 30] = '.';
        heron[R - 25][C + 31] = '.';
        heron[R - 25][C + 32] = '.';
        heron[R - 25][C + 33] = ':';
        heron[R - 25][C + 34] = ':';
        heron[R - 25][C + 35] = ':';
        heron[R - 25][C + 36] = '.';
        heron[R - 25][C + 37] = '\'';
        heron[R - 25][C + 38] = '-';
        heron[R - 25][C + 39] = '\'';
        heron[R - 25][C + 40] = '-';
        heron[R - 25][C + 41] = '.';
        heron[R - 24][C + 2] = '"';
        heron[R - 24][C + 3] = '"';
        heron[R - 24][C + 4] = '"';
        heron[R - 24][C + 5] = '"';
        heron[R - 24][C + 6] = '"';
        heron[R - 24][C + 7] = '"';
        heron[R - 24][C + 8] = '"';
        heron[R - 24][C + 9] = '"';
        heron[R - 24][C + 10] = '"';
        heron[R - 24][C + 11] = '"';
        heron[R - 24][C + 12] = '\'';
        heron[R - 24][C + 13] = '.';
        heron[R - 24][C + 21] = '.';
        heron[R - 24][C + 26] = '_';
        heron[R - 24][C + 27] = '.';
        heron[R - 24][C + 28] = ':';
        heron[R - 24][C + 29] = ':';
        heron[R - 24][C + 30] = ':';
        heron[R - 24][C + 31] = ':';
        heron[R - 24][C + 32] = ':';
        heron[R - 24][C + 33] = ':';
        heron[R - 24][C + 34] = ':';
        heron[R - 24][C + 35] = ':';
        heron[R - 24][C + 36] = ':';
        heron[R - 24][C + 37] = ':';
        heron[R - 24][C + 38] = '.';
        heron[R - 24][C + 39] = '\'';
        heron[R - 24][C + 40] = '\'';
        heron[R - 24][C + 41] = '-';
        heron[R - 24][C + 42] = '\'';
        heron[R - 24][C + 43] = '-';
        heron[R - 24][C + 44] = '.';
        heron[R - 23][C + 14] = ':';
        heron[R - 23][C + 16] = '-';
        heron[R - 23][C + 18] = '-';
        heron[R - 23][C + 19] = '-';
        heron[R - 23][C + 20] = '`';
        heron[R - 23][C + 25] = '(';
        heron[R - 23][C + 26] = '\'';
        heron[R - 23][C + 27] = ':';
        heron[R - 23][C + 28] = ':';
        heron[R - 23][C + 29] = ':';
        heron[R - 23][C + 30] = ':';
        heron[R - 23][C + 31] = ':';
        heron[R - 23][C + 32] = ':';
        heron[R - 23][C + 33] = ':';
        heron[R - 23][C + 34] = ':';
        heron[R - 23][C + 35] = ':';
        heron[R - 23][C + 36] = ':';
        heron[R - 23][C + 37] = ':';
        heron[R - 23][C + 38] = ':';
        heron[R - 23][C + 39] = ':';
        heron[R - 23][C + 40] = ':';
        heron[R - 23][C + 41] = '-';
        heron[R - 23][C + 42] = '.';
        heron[R - 23][C + 43] = '_';
        heron[R - 22][C + 15] = '(';
        heron[R - 22][C + 19] = '\'';
        heron[R - 22][C + 20] = '.';
        heron[R - 22][C + 21] = '_';
        heron[R - 22][C + 22] = '.';
        heron[R - 22][C + 25] = '\\';
        heron[R - 22][C + 31] = '\'';
        heron[R - 22][C + 32] = ':';
        heron[R - 22][C + 33] = ':';
        heron[R - 22][C + 34] = ':';
        heron[R - 22][C + 35] = ':';
        heron[R - 22][C + 36] = ':';
        heron[R - 22][C + 37] = ':';
        heron[R - 22][C + 38] = ':';
        heron[R - 22][C + 39] = ':';
        heron[R - 22][C + 40] = ':';
        heron[R - 22][C + 41] = ':';
        heron[R - 22][C + 42] = ':';
        heron[R - 22][C + 43] = ':';
        heron[R - 22][C + 44] = ':';
        heron[R - 22][C + 45] = '-';
        heron[R - 22][C + 46] = '.';
        heron[R - 21][C + 17] = ':';
        heron[R - 21][C + 19] = '\'';
        heron[R - 21][C + 20] = ':';
        heron[R - 21][C + 21] = '.';
        heron[R - 21][C + 22] = '.';
        heron[R - 21][C + 25] = '\'';
        heron[R - 21][C + 26] = '.';
        heron[R - 21][C + 30] = '_';
        heron[R - 21][C + 35] = '\'';
        heron[R - 21][C + 36] = ':';
        heron[R - 21][C + 37] = ':';
        heron[R - 21][C + 38] = ':';
        heron[R - 21][C + 39] = ':';
        heron[R - 21][C + 40] = ':';
        heron[R - 21][C + 41] = ':';
        heron[R - 21][C + 42] = ':';
        heron[R - 21][C + 43] = ':';
        heron[R - 21][C + 44] = ':';
        heron[R - 21][C + 45] = ':';
        heron[R - 21][C + 46] = ':';
        heron[R - 21][C + 47] = ':';
        heron[R - 21][C + 48] = '-';
        heron[R - 21][C + 49] = '.';
        heron[R - 20][C + 15] = '\'';
        heron[R - 20][C + 16] = '.';
        heron[R - 20][C + 17] = '.';
        heron[R - 20][C + 21] = '.';
        heron[R - 20][C + 24] = '.';
        heron[R - 20][C + 25] = '-';
        heron[R - 20][C + 26] = '-';
        heron[R - 20][C + 27] = '\'';
        heron[R - 20][C + 28] = '.';
        heron[R - 20][C + 29] = '_';
        heron[R - 20][C + 31] = '\'';
        heron[R - 20][C + 32] = '=';
        heron[R - 20][C + 33] = '-';
        heron[R - 20][C + 40] = '\'';
        heron[R - 20][C + 41] = ':';
        heron[R - 20][C + 42] = ':';
        heron[R - 20][C + 43] = ':';
        heron[R - 20][C + 44] = ':';
        heron[R - 20][C + 45] = ':';
        heron[R - 20][C + 46] = ':';
        heron[R - 20][C + 47] = ':';
        heron[R - 20][C + 48] = ':';
        heron[R - 20][C + 49] = ':';
        heron[R - 20][C + 50] = ':';
        heron[R - 20][C + 51] = '.';
        heron[R - 19][C + 16] = '\'';
        heron[R - 19][C + 17] = '.';
        heron[R - 19][C + 18] = '\'';
        heron[R - 19][C + 19] = '-';
        heron[R - 19][C + 20] = ':';
        heron[R - 19][C + 23] = '(';
        heron[R - 19][C + 30] = '\'';
        heron[R - 19][C + 31] = '-';
        heron[R - 19][C + 32] = '.';
        heron[R - 19][C + 33] = '_';
        heron[R - 19][C + 45] = '\'';
        heron[R - 19][C + 46] = ':';
        heron[R - 19][C + 47] = ':';
        heron[R - 19][C + 48] = ':';
        heron[R - 19][C + 49] = ':';
        heron[R - 19][C + 50] = ':';
        heron[R - 19][C + 51] = ':';
        heron[R - 19][C + 52] = ':';
        heron[R - 19][C + 53] = '.';
        heron[R - 18][C + 17] = '\'';
        heron[R - 18][C + 18] = '.';
        heron[R - 18][C + 21] = '.';
        heron[R - 18][C + 23] = ':';
        heron[R - 18][C + 27] = '-';
        heron[R - 18][C + 28] = '.';
        heron[R - 18][C + 39] = '\'';
        heron[R - 18][C + 40] = '\'';
        heron[R - 18][C + 41] = '=';
        heron[R - 18][C + 42] = '=';
        heron[R - 18][C + 43] = '.';
        heron[R - 18][C + 44] = '.';
        heron[R - 18][C + 45] = '_';
        heron[R - 18][C + 46] = '_';
        heron[R - 18][C + 47] = '_';
        heron[R - 18][C + 50] = '\'';
        heron[R - 18][C + 51] = ':';
        heron[R - 18][C + 52] = ':';
        heron[R - 18][C + 53] = ':';
        heron[R - 18][C + 54] = ':';
        heron[R - 18][C + 55] = '.';
        heron[R - 17][C + 19] = '\'';
        heron[R - 17][C + 20] = '-';
        heron[R - 17][C + 21] = '.';
        heron[R - 17][C + 23] = '\'';
        heron[R - 17][C + 32] = '-';
        heron[R - 17][C + 33] = '.';
        heron[R - 17][C + 34] = '_';
        heron[R - 17][C + 36] = '-';
        heron[R - 17][C + 37] = '.';
        heron[R - 17][C + 38] = '_';
        heron[R - 17][C + 50] = '.';
        heron[R - 17][C + 51] = '_';
        heron[R - 17][C + 53] = '"';
        heron[R - 17][C + 54] = '\'';
        heron[R - 17][C + 55] = ':';
        heron[R - 17][C + 56] = ':';
        heron[R - 17][C + 57] = '.';
        heron[R - 16][C + 21] = '\\';
        heron[R - 16][C + 22] = ':';
        heron[R - 16][C + 24] = '\'';
        heron[R - 16][C + 25] = '_';
        heron[R - 16][C + 26] = '_';
        heron[R - 16][C + 28] = '\'';
        heron[R - 16][C + 29] = '.';
        heron[R - 16][C + 30] = '_';
        heron[R - 16][C + 35] = '\'';
        heron[R - 16][C + 36] = '-';
        heron[R - 16][C + 37] = '=';
        heron[R - 16][C + 38] = '_';
        heron[R - 16][C + 44] = '\'';
        heron[R - 16][C + 45] = '.';
        heron[R - 16][C + 46] = '_';
        heron[R - 16][C + 47] = '_';
        heron[R - 16][C + 57] = '\'';
        heron[R - 16][C + 58] = ':';
        heron[R - 15][C + 24] = '\'';
        heron[R - 15][C + 25] = '.';
        heron[R - 15][C + 26] = '\'';
        heron[R - 15][C + 27] = '-';
        heron[R - 15][C + 28] = '.';
        heron[R - 15][C + 30] = '.';
        heron[R - 15][C + 31] = '.';
        heron[R - 15][C + 32] = '_';
        heron[R - 15][C + 33] = '_';
        heron[R - 15][C + 42] = '=';
        heron[R - 15][C + 43] = '=';
        heron[R - 15][C + 44] = '-';
        heron[R - 15][C + 47] = '.';
        heron[R - 15][C + 48] = '=';
        heron[R - 15][C + 49] = '=';
        heron[R - 15][C + 50] = '-';
        heron[R - 15][C + 51] = '.';
        heron[R - 15][C + 52] = '_';
        heron[R - 15][C + 55] = '=';
        heron[R - 15][C + 56] = '.';
        heron[R - 15][C + 58] = '\'';
        heron[R - 15][C + 59] = ',';
        heron[R - 14][C + 27] = '\'';
        heron[R - 14][C + 28] = '\'';
        heron[R - 14][C + 29] = '-';
        heron[R - 14][C + 30] = '.';
        heron[R - 14][C + 31] = '"';
        heron[R - 14][C + 32] = '-';
        heron[R - 14][C + 33] = '.';
        heron[R - 14][C + 34] = '.';
        heron[R - 14][C + 35] = '-';
        heron[R - 14][C + 36] = '-';
        heron[R - 14][C + 37] = '.';
        heron[R - 14][C + 38] = '.';
        heron[R - 14][C + 39] = '_';
        heron[R - 14][C + 40] = '_';
        heron[R - 14][C + 47] = '_';
        heron[R - 14][C + 56] = '.';
        heron[R - 14][C + 57] = '-';
        heron[R - 14][C + 58] = '.';
        heron[R - 14][C + 59] = '\'';
        heron[R - 14][C + 60] = '.';
        heron[R - 13][C + 30] = '"';
        heron[R - 13][C + 31] = '\'';
        heron[R - 13][C + 32] = '.';
        heron[R - 13][C + 34] = '.';
        heron[R - 13][C + 35] = '=';
        heron[R - 13][C + 36] = '=';
        heron[R - 13][C + 37] = '-';
        heron[R - 13][C + 38] = '-';
        heron[R - 13][C + 39] = '.';
        heron[R - 13][C + 40] = '\'';
        heron[R - 13][C + 41] = '-';
        heron[R - 13][C + 42] = '.';
        heron[R - 13][C + 43] = '.';
        heron[R - 13][C + 44] = '_';
        heron[R - 13][C + 47] = '\'';
        heron[R - 13][C + 48] = '-';
        heron[R - 13][C + 52] = '=';
        heron[R - 13][C + 53] = '.';
        heron[R - 13][C + 54] = '/';
        heron[R - 13][C + 56] = '/';
        heron[R - 13][C + 58] = '\'';
        heron[R - 13][C + 59] = '.';
        heron[R - 12][C + 31] = '\\';
        heron[R - 12][C + 33] = '\\';
        heron[R - 12][C + 39] = '/';
        heron[R - 12][C + 40] = '/';
        heron[R - 12][C + 41] = '\'';
        heron[R - 12][C + 42] = '-';
        heron[R - 12][C + 43] = '-';
        heron[R - 12][C + 44] = '.';
        heron[R - 12][C + 45] = '_';
        heron[R - 12][C + 46] = '_';
        heron[R - 12][C + 48] = '.';
        heron[R - 12][C + 49] = '.';
        heron[R - 12][C + 50] = '.';
        heron[R - 12][C + 51] = '_';
        heron[R - 12][C + 52] = '_';
        heron[R - 12][C + 54] = '=';
        heron[R - 12][C + 55] = '-';
        heron[R - 12][C + 56] = '.';
        heron[R - 12][C + 57] = '_';
        heron[R - 12][C + 58] = '/';
        heron[R - 12][C + 60] = '/';
        heron[R - 12][C + 61] = '\'';
        heron[R - 12][C + 62] = '.';
        heron[R - 11][C + 36] = ')';
        heron[R - 11][C + 37] = '"';
        heron[R - 11][C + 38] = ')';
        heron[R - 11][C + 42] = '/';
        heron[R - 11][C + 43] = '/';
        heron[R - 11][C + 51] = '\'';
        heron[R - 11][C + 52] = '"';
        heron[R - 11][C + 53] = '\'';
        heron[R - 11][C + 54] = '\'';
        heron[R - 11][C + 55] = '-';
        heron[R - 11][C + 56] = '-';
        heron[R - 11][C + 57] = '.';
        heron[R - 11][C + 58] = '.';
        heron[R - 11][C + 59] = '.';
        heron[R - 11][C + 60] = '.';
        heron[R - 11][C + 61] = '/';
        heron[R - 11][C + 62] = '/';
        heron[R - 10][C + 34] = '.';
        heron[R - 10][C + 35] = '.';
        heron[R - 10][C + 36] = '\'';
        heron[R - 10][C + 37] = '.';
        heron[R - 10][C + 38] = '/';
        heron[R - 10][C + 39] = '/';
        heron[R - 10][C + 44] = 's';
        heron[R - 10][C + 45] = 'l';
        heron[R - 10][C + 46] = 'i';
        heron[R - 10][C + 47] = 'p';
        heron[R - 10][C + 57] = '\'';
        heron[R - 10][C + 58] = '-';
        heron[R - 10][C + 59] = '-';
        heron[R - 10][C + 60] = '.';
        heron[R - 10][C + 61] = '\\';
        heron[R - 9][C + 22] = '_';
        heron[R - 9][C + 28] = '.';
        heron[R - 9][C + 29] = ',';
        heron[R - 9][C + 30] = '.';
        heron[R - 9][C + 31] = '.';
        heron[R - 9][C + 34] = '\'';
        heron[R - 9][C + 35] = '.';
        heron[R - 9][C + 36] = '_';
        heron[R - 9][C + 37] = '.';
        heron[R - 9][C + 38] = ':';
        heron[R - 9][C + 39] = '.';
        heron[R - 8][C + 21] = '\'';
        heron[R - 8][C + 22] = ':';
        heron[R - 8][C + 23] = ':';
        heron[R - 8][C + 24] = '-';
        heron[R - 8][C + 25] = '.';
        heron[R - 8][C + 26] = '.';
        heron[R - 8][C + 27] = '.';
        heron[R - 8][C + 28] = '.';
        heron[R - 8][C + 32] = ',';
        heron[R - 8][C + 33] = ':';
        heron[R - 8][C + 37] = '\'';
        heron[R - 8][C + 38] = '\'';
        heron[R - 8][C + 39] = '=';
        heron[R - 7][C + 24] = '"';
        heron[R - 7][C + 25] = ':';
        heron[R - 7][C + 27] = '.';
        heron[R - 6][C + 21] = '.';
        heron[R - 6][C + 22] = '`';
        heron[R - 6][C + 23] = '.';
        heron[R - 6][C + 24] = '-';
        heron[R - 6][C + 25] = '.';
        heron[R - 6][C + 26] = ':';
        heron[R - 6][C + 27] = '.';
        heron[R - 5][C + 20] = ':';
        heron[R - 5][C + 21] = '.';
        heron[R - 5][C + 22] = '`';
        heron[R - 5][C + 27] = '\'';
        heron[R - 5][C + 28] = ':';
        heron[R - 5][C + 29] = '.';
        heron[R - 4][C + 20] = '\'';

    }
}
void DrawDragon(char dragon1[][mapC], int R, int C, int dir)
{

    if (dir == 1)
    {
        dragon1[R - 15][C + 0] = '_';
        dragon1[R - 15][C + 1] = '_';
        dragon1[R - 15][C + 2] = '_';
        dragon1[R - 15][C + 3] = '_';
        dragon1[R - 15][C + 4] = '_';
        dragon1[R - 15][C + 5] = '_';
        dragon1[R - 15][C + 6] = '_';
        dragon1[R - 15][C + 7] = '_';
        dragon1[R - 15][C + 8] = '_';
        dragon1[R - 15][C + 9] = '_';
        dragon1[R - 15][C + 10] = '_';
        dragon1[R - 15][C + 11] = '_';

        dragon1[R - 14][C + 33] = '(';
        dragon1[R - 14][C + 34] = '-';
        dragon1[R - 14][C + 35] = '.';
        dragon1[R - 14][C + 36] = '.';
        dragon1[R - 14][C + 37] = '_';
        dragon1[R - 14][C + 38] = '_';
        dragon1[R - 14][C + 39] = '_';
        dragon1[R - 14][C + 40] = '_';
        dragon1[R - 14][C + 41] = '_';
        dragon1[R - 14][C + 42] = '_';
        dragon1[R - 14][C + 43] = '_';
        dragon1[R - 14][C + 44] = '_';
        dragon1[R - 14][C + 45] = '.';
        dragon1[R - 14][C + 46] = '.';
        dragon1[R - 14][C + 47] = '.';
        dragon1[R - 14][C + 48] = '.';
        dragon1[R - 14][C + 49] = '-';
        dragon1[R - 14][C + 50] = '-';
        dragon1[R - 14][C + 51] = '-';
        dragon1[R - 14][C + 52] = '\'';
        dragon1[R - 14][C + 53] = '\'';
        dragon1[R - 14][C + 56] = '_';
        dragon1[R - 14][C + 57] = '_';
        dragon1[R - 14][C + 58] = '_';
        dragon1[R - 14][C + 59] = '_';
        dragon1[R - 14][C + 60] = '.';
        dragon1[R - 14][C + 61] = '.';
        dragon1[R - 14][C + 62] = '.';
        dragon1[R - 14][C + 63] = '_';
        dragon1[R - 14][C + 64] = '.';
        dragon1[R - 14][C + 65] = '-';

        dragon1[R - 13][C + 34] = '\\';
        dragon1[R - 13][C + 35] = '\\';
        dragon1[R - 13][C + 36] = '`';
        dragon1[R - 13][C + 37] = '.';
        dragon1[R - 13][C + 38] = '.';
        dragon1[R - 13][C + 39] = '.';
        dragon1[R - 13][C + 40] = ',';
        dragon1[R - 13][C + 41] = '.';
        dragon1[R - 13][C + 42] = '-';
        dragon1[R - 13][C + 43] = '-';
        dragon1[R - 13][C + 44] = '-';
        dragon1[R - 13][C + 45] = '\'';
        dragon1[R - 13][C + 46] = '\'';
        dragon1[R - 13][C + 47] = '\'';
        dragon1[R - 13][C + 53] = ',';
        dragon1[R - 13][C + 54] = '\'';

        dragon1[R - 12][C + 34] = ';';
        dragon1[R - 12][C + 36] = ')';
        dragon1[R - 12][C + 37] = '.';
        dragon1[R - 12][C + 44] = '_';
        dragon1[R - 12][C + 45] = '_';
        dragon1[R - 12][C + 46] = '.';
        dragon1[R - 12][C + 47] = '.';
        dragon1[R - 12][C + 48] = '-';
        dragon1[R - 12][C + 49] = '\'';
        dragon1[R - 12][C + 50] = '-';
        dragon1[R - 12][C + 51] = '.';
        dragon1[R - 12][C + 58] = '/';

        dragon1[R - 11][C + 33] = '/';
        dragon1[R - 11][C + 35] = '/';
        dragon1[R - 11][C + 41] = '.';
        dragon1[R - 11][C + 42] = '-';
        dragon1[R - 11][C + 43] = '\'';
        dragon1[R - 11][C + 45] = '_';
        dragon1[R - 11][C + 46] = ',';
        dragon1[R - 11][C + 47] = '.';
        dragon1[R - 11][C + 48] = ';';
        dragon1[R - 11][C + 49] = ';';
        dragon1[R - 11][C + 50] = '.';
        dragon1[R - 11][C + 52] = '`';
        dragon1[R - 11][C + 53] = '-';
        dragon1[R - 11][C + 54] = '.';
        dragon1[R - 11][C + 55] = '_';
        dragon1[R - 11][C + 56] = ',';
        dragon1[R - 11][C + 57] = '\'';

        dragon1[R - 10][C + 32] = '/';
        dragon1[R - 10][C + 34] = '/';
        dragon1[R - 10][C + 38] = ',';
        dragon1[R - 10][C + 39] = '-';
        dragon1[R - 10][C + 40] = '\'';
        dragon1[R - 10][C + 42] = '_';
        dragon1[R - 10][C + 43] = '.';
        dragon1[R - 10][C + 44] = '-';
        dragon1[R - 10][C + 45] = '\'';
        dragon1[R - 10][C + 48] = '/';
        dragon1[R - 10][C + 49] = '/';
        dragon1[R - 10][C + 53] = '`';
        dragon1[R - 10][C + 54] = '-';
        dragon1[R - 10][C + 55] = '-';
        dragon1[R - 10][C + 56] = '.';
        dragon1[R - 10][C + 57] = '_';
        dragon1[R - 10][C + 58] = '`';
        dragon1[R - 10][C + 59] = '.';
        dragon1[R - 10][C + 60] = '_';

        dragon1[R - 9][C + 30] = ',';
        dragon1[R - 9][C + 31] = '\'';
        dragon1[R - 9][C + 32] = ',';
        dragon1[R - 9][C + 33] = '\'';
        dragon1[R - 9][C + 34] = '_';
        dragon1[R - 9][C + 35] = '.';
        dragon1[R - 9][C + 36] = '-';
        dragon1[R - 9][C + 37] = '\'';
        dragon1[R - 9][C + 39] = ',';
        dragon1[R - 9][C + 40] = '-';
        dragon1[R - 9][C + 41] = '\'';
        dragon1[R - 9][C + 43] = '_';
        dragon1[R - 9][C + 44] = '.';
        dragon1[R - 9][C + 45] = '-';
        dragon1[R - 9][C + 47] = '(';
        dragon1[R - 9][C + 48] = '(';
        dragon1[R - 9][C + 50] = '=';
        dragon1[R - 9][C + 51] = '-';
        dragon1[R - 9][C + 56] = '-';
        dragon1[R - 9][C + 57] = '.';
        dragon1[R - 9][C + 59] = '-';
        dragon1[R - 9][C + 60] = '.';
        dragon1[R - 9][C + 61] = '_';
        dragon1[R - 9][C + 62] = '-';
        dragon1[R - 9][C + 63] = '.';
        dragon1[R - 9][C + 64] = '_';
        dragon1[R - 9][C + 65] = '_';
        dragon1[R - 9][C + 66] = '_';
        dragon1[R - 9][C + 67] = '_';
        dragon1[R - 9][C + 68] = '_';

        dragon1[R - 8][C + 28] = ',';
        dragon1[R - 8][C + 29] = ';';
        dragon1[R - 8][C + 30] = '.';
        dragon1[R - 8][C + 31] = '\'';
        dragon1[R - 8][C + 32] = '\'';
        dragon1[R - 8][C + 33] = '.';
        dragon1[R - 8][C + 34] = '.';
        dragon1[R - 8][C + 35] = '-';
        dragon1[R - 8][C + 36] = '\'';
        dragon1[R - 8][C + 40] = '_';
        dragon1[R - 8][C + 41] = '.';
        dragon1[R - 8][C + 42] = '.';
        dragon1[R - 8][C + 43] = '-';
        dragon1[R - 8][C + 44] = '-';
        dragon1[R - 8][C + 45] = '.';
        dragon1[R - 8][C + 46] = '\\';
        dragon1[R - 8][C + 47] = '\\';
        dragon1[R - 8][C + 48] = '.';
        dragon1[R - 8][C + 49] = '-';
        dragon1[R - 8][C + 50] = '-';
        dragon1[R - 8][C + 51] = '\'';
        dragon1[R - 8][C + 52] = '`';
        dragon1[R - 8][C + 53] = '-';
        dragon1[R - 8][C + 54] = '-';
        dragon1[R - 8][C + 55] = '.';
        dragon1[R - 8][C + 56] = '.';
        dragon1[R - 8][C + 57] = '_';
        dragon1[R - 8][C + 58] = '`';
        dragon1[R - 8][C + 59] = '`';
        dragon1[R - 8][C + 60] = '-';
        dragon1[R - 8][C + 61] = '.';
        dragon1[R - 8][C + 62] = '`';
        dragon1[R - 8][C + 63] = '-';
        dragon1[R - 8][C + 64] = '.';
        dragon1[R - 8][C + 65] = '_';
        dragon1[R - 8][C + 66] = '`';
        dragon1[R - 8][C + 67] = '.';

        dragon1[R - 7][C + 13] = '_';
        dragon1[R - 7][C + 24] = '|';
        dragon1[R - 7][C + 25] = '\\';
        dragon1[R - 7][C + 26] = ',';
        dragon1[R - 7][C + 27] = '\'';
        dragon1[R - 7][C + 29] = '.';
        dragon1[R - 7][C + 30] = '-';
        dragon1[R - 7][C + 31] = '\'';
        dragon1[R - 7][C + 32] = '\'';
        dragon1[R - 7][C + 41] = '-';
        dragon1[R - 7][C + 42] = '\'';
        dragon1[R - 7][C + 43] = '`';
        dragon1[R - 7][C + 44] = '-';
        dragon1[R - 7][C + 45] = '-';
        dragon1[R - 7][C + 46] = '-';
        dragon1[R - 7][C + 47] = '\'';
        dragon1[R - 7][C + 48] = '`';
        dragon1[R - 7][C + 49] = '-';
        dragon1[R - 7][C + 50] = '.';
        dragon1[R - 7][C + 51] = '.';
        dragon1[R - 7][C + 52] = '.';
        dragon1[R - 7][C + 53] = ',';
        dragon1[R - 7][C + 54] = '.';
        dragon1[R - 7][C + 55] = '_';
        dragon1[R - 7][C + 58] = '`';
        dragon1[R - 7][C + 59] = '-';
        dragon1[R - 7][C + 60] = '.';
        dragon1[R - 7][C + 61] = '-';
        dragon1[R - 7][C + 62] = '.';
        dragon1[R - 7][C + 63] = '-';
        dragon1[R - 7][C + 64] = '.';
        dragon1[R - 7][C + 65] = '.';

        dragon1[R - 6][C + 2] = '_';
        dragon1[R - 6][C + 8] = '.';
        dragon1[R - 6][C + 9] = '-';
        dragon1[R - 6][C + 10] = ',';
        dragon1[R - 6][C + 11] = '\'';
        dragon1[R - 6][C + 12] = '(';
        dragon1[R - 6][C + 13] = ')';
        dragon1[R - 6][C + 14] = '\\';
        dragon1[R - 6][C + 15] = ')';
        dragon1[R - 6][C + 16] = '\\';
        dragon1[R - 6][C + 17] = '-';
        dragon1[R - 6][C + 18] = '\'';
        dragon1[R - 6][C + 19] = '\'';
        dragon1[R - 6][C + 21] = '`';
        dragon1[R - 6][C + 27] = '_';
        dragon1[R - 6][C + 28] = '_';
        dragon1[R - 6][C + 29] = '_';
        dragon1[R - 6][C + 32] = '.';
        dragon1[R - 6][C + 43] = '`';
        dragon1[R - 6][C + 49] = '\\';
        dragon1[R - 6][C + 56] = '`';
        dragon1[R - 6][C + 57] = '-';
        dragon1[R - 6][C + 58] = '-';
        dragon1[R - 6][C + 59] = '.';

        dragon1[R - 5][C + 0] = ',';
        dragon1[R - 5][C + 1] = '\'';
        dragon1[R - 5][C + 2] = ',';
        dragon1[R - 5][C + 3] = ')';
        dragon1[R - 5][C + 4] = '-';
        dragon1[R - 5][C + 5] = '-';
        dragon1[R - 5][C + 6] = '-';
        dragon1[R - 5][C + 7] = '\'';
        dragon1[R - 5][C + 9] = '/';
        dragon1[R - 5][C + 10] = '|';
        dragon1[R - 5][C + 11] = ')';
        dragon1[R - 5][C + 22] = '`';
        dragon1[R - 5][C + 28] = '`';
        dragon1[R - 5][C + 35] = '`';
        dragon1[R - 5][C + 36] = '`';
        dragon1[R - 5][C + 37] = '-';
        dragon1[R - 5][C + 38] = '.';
        dragon1[R - 5][C + 42] = '`';
        dragon1[R - 5][C + 48] = '/';
        dragon1[R - 5][C + 54] = '/';
        dragon1[R - 5][C + 60] = '`';
        dragon1[R - 5][C + 66] = '`';
        dragon1[R - 5][C + 67] = '-';
        dragon1[R - 5][C + 68] = '.';

        dragon1[R - 4][C + 0] = '\\';
        dragon1[R - 4][C + 1] = '-';
        dragon1[R - 4][C + 2] = '-';
        dragon1[R - 4][C + 3] = '.';
        dragon1[R - 4][C + 6] = '\'';
        dragon1[R - 4][C + 7] = '`';
        dragon1[R - 4][C + 10] = '`';
        dragon1[R - 4][C + 26] = '_';
        dragon1[R - 4][C + 27] = '_';
        dragon1[R - 4][C + 28] = '.';
        dragon1[R - 4][C + 29] = '.';
        dragon1[R - 4][C + 30] = '-';
        dragon1[R - 4][C + 31] = '.';
        dragon1[R - 4][C + 34] = '\\';
        dragon1[R - 4][C + 40] = '.';
        dragon1[R - 4][C + 42] = '(';
        dragon1[R - 4][C + 46] = '<';
        dragon1[R - 4][C + 48] = '_';
        dragon1[R - 4][C + 49] = '.';
        dragon1[R - 4][C + 50] = '.';
        dragon1[R - 4][C + 51] = '.';
        dragon1[R - 4][C + 52] = '-';
        dragon1[R - 4][C + 53] = '-';
        dragon1[R - 4][C + 54] = '-';
        dragon1[R - 4][C + 55] = '-';
        dragon1[R - 4][C + 56] = '-';
        dragon1[R - 4][C + 57] = '.';
        dragon1[R - 4][C + 58] = '.';
        dragon1[R - 4][C + 59] = '.';
        dragon1[R - 4][C + 63] = '`';
        dragon1[R - 4][C + 64] = '.';

        dragon1[R - 3][C + 1] = '\\';
        dragon1[R - 3][C + 2] = ',';
        dragon1[R - 3][C + 3] = '-';
        dragon1[R - 3][C + 4] = '-';
        dragon1[R - 3][C + 5] = '.';
        dragon1[R - 3][C + 6] = '.';
        dragon1[R - 3][C + 7] = '_';
        dragon1[R - 3][C + 8] = '.';
        dragon1[R - 3][C + 10] = '\\';
        dragon1[R - 3][C + 11] = '\\';
        dragon1[R - 3][C + 13] = '.';
        dragon1[R - 3][C + 14] = '-';
        dragon1[R - 3][C + 15] = '.';
        dragon1[R - 3][C + 16] = '\\';
        dragon1[R - 3][C + 17] = '-';
        dragon1[R - 3][C + 18] = '-';
        dragon1[R - 3][C + 19] = '-';
        dragon1[R - 3][C + 20] = '-';
        dragon1[R - 3][C + 21] = '\'';
        dragon1[R - 3][C + 22] = '\'';
        dragon1[R - 3][C + 23] = ';';
        dragon1[R - 3][C + 24] = '`';
        dragon1[R - 3][C + 25] = ',';
        dragon1[R - 3][C + 26] = '.';
        dragon1[R - 3][C + 27] = '.';
        dragon1[R - 3][C + 28] = '-';
        dragon1[R - 3][C + 29] = '.';
        dragon1[R - 3][C + 30] = '_';
        dragon1[R - 3][C + 31] = '_';
        dragon1[R - 3][C + 33] = '\\';
        dragon1[R - 3][C + 36] = '\\';
        dragon1[R - 3][C + 43] = ',';
        dragon1[R - 3][C + 44] = '`';
        dragon1[R - 3][C + 45] = '_';
        dragon1[R - 3][C + 46] = '.';
        dragon1[R - 3][C + 48] = '.';
        dragon1[R - 3][C + 49] = ',';
        dragon1[R - 3][C + 50] = '-';
        dragon1[R - 3][C + 51] = '\'';
        dragon1[R - 3][C + 52] = '-';
        dragon1[R - 3][C + 53] = '-';
        dragon1[R - 3][C + 54] = '\'';
        dragon1[R - 3][C + 55] = '-';
        dragon1[R - 3][C + 56] = '-';
        dragon1[R - 3][C + 57] = '-';
        dragon1[R - 3][C + 58] = '\'';
        dragon1[R - 3][C + 59] = '\'';
        dragon1[R - 3][C + 60] = '.';
        dragon1[R - 3][C + 63] = ')';

        dragon1[R - 2][C + 11] = '.';
        dragon1[R - 2][C + 12] = '\\';
        dragon1[R - 2][C + 13] = '.';
        dragon1[R - 2][C + 14] = '\\';
        dragon1[R - 2][C + 17] = '`';
        dragon1[R - 2][C + 18] = '_';
        dragon1[R - 2][C + 19] = '.';
        dragon1[R - 2][C + 20] = '-';
        dragon1[R - 2][C + 21] = '.';
        dragon1[R - 2][C + 22] = '.';
        dragon1[R - 2][C + 23] = '\'';
        dragon1[R - 2][C + 25] = ',';
        dragon1[R - 2][C + 26] = '\'';
        dragon1[R - 2][C + 30] = ',';
        dragon1[R - 2][C + 31] = '-';
        dragon1[R - 2][C + 32] = '.';
        dragon1[R - 2][C + 33] = '.';
        dragon1[R - 2][C + 34] = '\'';
        dragon1[R - 2][C + 37] = '/';
        dragon1[R - 2][C + 38] = '.';
        dragon1[R - 2][C + 39] = '.';
        dragon1[R - 2][C + 40] = ',';
        dragon1[R - 2][C + 41] = '-';
        dragon1[R - 2][C + 42] = '\'';
        dragon1[R - 2][C + 43] = '\'';
        dragon1[R - 2][C + 44] = '(';
        dragon1[R - 2][C + 45] = ',';
        dragon1[R - 2][C + 47] = ',';
        dragon1[R - 2][C + 48] = '\'';
        dragon1[R - 2][C + 50] = ';';
        dragon1[R - 2][C + 52] = '(';
        dragon1[R - 2][C + 54] = '_';
        dragon1[R - 2][C + 55] = '_';
        dragon1[R - 2][C + 56] = '_';
        dragon1[R - 2][C + 57] = '_';
        dragon1[R - 2][C + 58] = '_';
        dragon1[R - 2][C + 59] = '_';
        dragon1[R - 2][C + 60] = '_';
        dragon1[R - 2][C + 61] = '`';
        dragon1[R - 2][C + 62] = '.';
        dragon1[R - 2][C + 63] = '.';
        dragon1[R - 2][C + 64] = '\'';
        dragon1[R - 2][C + 65] = '_';
        dragon1[R - 2][C + 66] = '_';

        dragon1[R - 1][C + 19] = '(';
        dragon1[R - 1][C + 20] = '(';
        dragon1[R - 1][C + 21] = ',';
        dragon1[R - 1][C + 22] = '(';
        dragon1[R - 1][C + 23] = ',';
        dragon1[R - 1][C + 24] = '(';
        dragon1[R - 1][C + 29] = '(';
        dragon1[R - 1][C + 30] = '(';
        dragon1[R - 1][C + 31] = ',';
        dragon1[R - 1][C + 32] = '(';
        dragon1[R - 1][C + 33] = ',';
        dragon1[R - 1][C + 34] = ',';
        dragon1[R - 1][C + 35] = '\'';
        dragon1[R - 1][C + 38] = '`';
        dragon1[R - 1][C + 39] = '`';
        dragon1[R - 1][C + 40] = '\'';
        dragon1[R - 1][C + 41] = '-';
        dragon1[R - 1][C + 42] = '-';
        dragon1[R - 1][C + 44] = '\'';
        dragon1[R - 1][C + 45] = '.';
        dragon1[R - 1][C + 46] = '(';
        dragon1[R - 1][C + 47] = '\\';
        dragon1[R - 1][C + 50] = '`';
        dragon1[R - 1][C + 51] = '.';
        dragon1[R - 1][C + 52] = ',';
        dragon1[R - 1][C + 53] = '.';
        dragon1[R - 1][C + 54] = '.';
        dragon1[R - 1][C + 55] = '_';
        dragon1[R - 1][C + 56] = '_';
        dragon1[R - 1][C + 57] = '_';
        dragon1[R - 1][C + 58] = '_';
        dragon1[R - 1][C + 59] = '_';
        dragon1[R - 1][C + 60] = '_';
        dragon1[R - 1][C + 64] = 'S';
        dragon1[R - 1][C + 65] = 'S';
        dragon1[R - 1][C + 66] = 't';

        dragon1[R - 0][C + 54] = '`';
        dragon1[R - 0][C + 55] = '-';
        dragon1[R - 0][C + 56] = '-';
        dragon1[R - 0][C + 57] = '-';
        dragon1[R - 0][C + 58] = '-';
        dragon1[R - 0][C + 59] = '-';
        dragon1[R - 0][C + 60] = '-';
        dragon1[R - 0][C + 61] = '-';
        dragon1[R - 0][C + 62] = '-';
        dragon1[R - 0][C + 63] = '.';
        dragon1[R - 0][C + 64] = '.';
        dragon1[R - 0][C + 65] = '.';
        dragon1[R - 0][C + 66] = '_';
        dragon1[R - 0][C + 67] = '`';
        dragon1[R - 0][C + 68] = '-';
        dragon1[R - 0][C + 69] = '-';
        dragon1[R - 0][C + 70] = '.';
        dragon1[R - 0][C + 71] = '_';
    }
    else
    {
        dragon1[R - 29][C + 0] = '_';
        dragon1[R - 29][C + 1] = '_';
        dragon1[R - 28][C + 21] = '.';
        dragon1[R - 28][C + 22] = '-';
        dragon1[R - 28][C + 23] = '\'';
        dragon1[R - 28][C + 24] = '.';
        dragon1[R - 28][C + 25] = '-';
        dragon1[R - 28][C + 26] = '\'';
        dragon1[R - 28][C + 27] = '-';
        dragon1[R - 28][C + 28] = '.';
        dragon1[R - 28][C + 29] = '_';
        dragon1[R - 27][C + 18] = '.';
        dragon1[R - 27][C + 19] = '-';
        dragon1[R - 27][C + 20] = '\'';
        dragon1[R - 27][C + 21] = '.';
        dragon1[R - 27][C + 29] = '\'';
        dragon1[R - 27][C + 30] = '-';
        dragon1[R - 27][C + 31] = '.';
        dragon1[R - 27][C + 32] = '\'';
        dragon1[R - 27][C + 33] = '-';
        dragon1[R - 27][C + 34] = '.';
        dragon1[R - 27][C + 35] = '_';
        dragon1[R - 27][C + 37] = '_';
        dragon1[R - 27][C + 38] = '.';
        dragon1[R - 27][C + 39] = '-';
        dragon1[R - 27][C + 40] = '-';
        dragon1[R - 27][C + 41] = '.';
        dragon1[R - 26][C + 11] = '-';
        dragon1[R - 26][C + 12] = '.';
        dragon1[R - 26][C + 13] = '.';
        dragon1[R - 26][C + 14] = '\'';
        dragon1[R - 26][C + 15] = '\\';
        dragon1[R - 26][C + 16] = ',';
        dragon1[R - 26][C + 17] = '-';
        dragon1[R - 26][C + 18] = ',';
        dragon1[R - 26][C + 19] = '/';
        dragon1[R - 26][C + 20] = '.';
        dragon1[R - 26][C + 21] = '.';
        dragon1[R - 26][C + 22] = '-';
        dragon1[R - 26][C + 25] = '_';
        dragon1[R - 26][C + 35] = '.';
        dragon1[R - 26][C + 36] = '\'';
        dragon1[R - 26][C + 40] = '\\';
        dragon1[R - 26][C + 44] = '\'';
        dragon1[R - 26][C + 45] = '-';
        dragon1[R - 26][C + 46] = '-';
        dragon1[R - 26][C + 47] = '-';
        dragon1[R - 26][C + 48] = '-';
        dragon1[R - 26][C + 49] = '.';
        dragon1[R - 26][C + 50] = '_';

        dragon1[R - 25][C + 12] = ')';
        dragon1[R - 25][C + 13] = '.';
        dragon1[R - 25][C + 15] = '/';
        dragon1[R - 25][C + 16] = '_';
        dragon1[R - 25][C + 18] = '\\';
        dragon1[R - 25][C + 19] = '\'';
        dragon1[R - 25][C + 21] = '(';
        dragon1[R - 25][C + 23] = '\'';
        dragon1[R - 25][C + 25] = '\'';
        dragon1[R - 25][C + 26] = '.';
        dragon1[R - 25][C + 36] = '\'';
        dragon1[R - 25][C + 37] = '-';
        dragon1[R - 25][C + 40] = '\'';
        dragon1[R - 25][C + 41] = '/';
        dragon1[R - 25][C + 42] = '\'';
        dragon1[R - 25][C + 43] = '-';
        dragon1[R - 25][C + 44] = '-';
        dragon1[R - 25][C + 45] = '-';
        dragon1[R - 25][C + 46] = '-';
        dragon1[R - 25][C + 47] = '-';
        dragon1[R - 25][C + 48] = '.';
        dragon1[R - 25][C + 49] = '\'';
        dragon1[R - 25][C + 50] = '-';
        dragon1[R - 25][C + 51] = '.';
        dragon1[R - 25][C + 52] = '_';
        dragon1[R - 25][C + 53] = '_';

        dragon1[R - 24][C + 12] = '\'';
        dragon1[R - 24][C + 13] = '.';
        dragon1[R - 24][C + 14] = '.';
        dragon1[R - 24][C + 15] = '\'';
        dragon1[R - 24][C + 21] = '\'';
        dragon1[R - 24][C + 22] = '-';
        dragon1[R - 24][C + 23] = 'r';
        dragon1[R - 24][C + 27] = '_';
        dragon1[R - 24][C + 34] = '.';
        dragon1[R - 24][C + 35] = '-';
        dragon1[R - 24][C + 36] = '.';
        dragon1[R - 24][C + 44] = '\'';
        dragon1[R - 24][C + 45] = '-';
        dragon1[R - 24][C + 46] = '.';
        dragon1[R - 24][C + 47] = '_';
        dragon1[R - 24][C + 49] = '\\';

        dragon1[R - 23][C + 12] = '\'';
        dragon1[R - 23][C + 13] = '.';
        dragon1[R - 23][C + 14] = '\\';
        dragon1[R - 23][C + 15] = '.';
        dragon1[R - 23][C + 17] = 'Y';
        dragon1[R - 23][C + 19] = '.';
        dragon1[R - 23][C + 20] = ')';
        dragon1[R - 23][C + 21] = '.';
        dragon1[R - 23][C + 22] = '\'';
        dragon1[R - 23][C + 30] = '(';
        dragon1[R - 23][C + 32] = '.';
        dragon1[R - 23][C + 33] = '\'';
        dragon1[R - 23][C + 36] = '.';
        dragon1[R - 23][C + 43] = '.';
        dragon1[R - 23][C + 44] = '\\';
        dragon1[R - 23][C + 55] = '\'';
        dragon1[R - 23][C + 56] = '\\';
        dragon1[R - 23][C + 57] = '\'';
        dragon1[R - 23][C + 58] = '.';

        dragon1[R - 22][C + 12] = '.';
        dragon1[R - 22][C + 13] = '-';
        dragon1[R - 22][C + 14] = '\'';
        dragon1[R - 22][C + 15] = ')';
        dragon1[R - 22][C + 16] = '\'';
        dragon1[R - 22][C + 17] = '|';
        dragon1[R - 22][C + 18] = '\'';
        dragon1[R - 22][C + 19] = '/';
        dragon1[R - 22][C + 20] = '\'';
        dragon1[R - 22][C + 21] = '-';
        dragon1[R - 22][C + 22] = '.';
        dragon1[R - 22][C + 31] = '\\';
        dragon1[R - 22][C + 32] = ')';
        dragon1[R - 22][C + 37] = ')';
        dragon1[R - 22][C + 44] = '\'';
        dragon1[R - 22][C + 45] = '\'';
        dragon1[R - 22][C + 46] = ',';
        dragon1[R - 22][C + 47] = '_';
        dragon1[R - 22][C + 54] = '.';
        dragon1[R - 22][C + 55] = 'c';
        dragon1[R - 22][C + 56] = '.';
        dragon1[R - 22][C + 57] = '\\';

        dragon1[R - 21][C + 14] = '.';
        dragon1[R - 21][C + 15] = '<';
        dragon1[R - 21][C + 16] = ',';
        dragon1[R - 21][C + 18] = ',';
        dragon1[R - 21][C + 19] = '>';
        dragon1[R - 21][C + 20] = '.';
        dragon1[R - 21][C + 31] = '|';
        dragon1[R - 21][C + 35] = '_';
        dragon1[R - 21][C + 36] = '/';
        dragon1[R - 21][C + 37] = '\\';
        dragon1[R - 21][C + 46] = '.';
        dragon1[R - 21][C + 48] = '\'';
        dragon1[R - 21][C + 49] = ',';
        dragon1[R - 21][C + 53] = ':';
        dragon1[R - 21][C + 57] = ':';
        dragon1[R - 21][C + 59] = '\\';
        dragon1[R - 21][C + 60] = '\\';

        dragon1[R - 20][C + 13] = '.';
        dragon1[R - 20][C + 14] = '\'';
        dragon1[R - 20][C + 16] = '\\';
        dragon1[R - 20][C + 17] = '_';
        dragon1[R - 20][C + 18] = '/';
        dragon1[R - 20][C + 20] = '\'';
        dragon1[R - 20][C + 21] = '.';
        dragon1[R - 20][C + 30] = '/';
        dragon1[R - 20][C + 33] = '.';
        dragon1[R - 20][C + 34] = '\'';
        dragon1[R - 20][C + 38] = '|';
        dragon1[R - 20][C + 49] = '\'';
        dragon1[R - 20][C + 50] = '.';
        dragon1[R - 20][C + 56] = '.';
        dragon1[R - 20][C + 57] = '\'';
        dragon1[R - 20][C + 60] = '\\';
        dragon1[R - 20][C + 61] = ')';

        dragon1[R - 19][C + 29] = '/';
        dragon1[R - 19][C + 31] = '.';
        dragon1[R - 19][C + 32] = '-';
        dragon1[R - 19][C + 33] = '\'';
        dragon1[R - 19][C + 38] = '\'';
        dragon1[R - 19][C + 39] = '-';
        dragon1[R - 19][C + 40] = '.';
        dragon1[R - 19][C + 49] = ':';
        dragon1[R - 19][C + 51] = '\\';
        dragon1[R - 19][C + 55] = '_';
        dragon1[R - 19][C + 56] = ';';
        dragon1[R - 19][C + 60] = '|';
        dragon1[R - 19][C + 61] = '|';

        dragon1[R - 18][C + 28] = '/';
        dragon1[R - 18][C + 30] = '/';
        dragon1[R - 18][C + 35] = '_';
        dragon1[R - 18][C + 41] = '\\';
        dragon1[R - 18][C + 42] = '_';
        dragon1[R - 18][C + 49] = '\'';
        dragon1[R - 18][C + 50] = '.';
        dragon1[R - 18][C + 51] = '\'';
        dragon1[R - 18][C + 52] = '\\';
        dragon1[R - 18][C + 54] = '\'';
        dragon1[R - 18][C + 56] = '/';
        dragon1[R - 18][C + 60] = '|';
        dragon1[R - 18][C + 61] = '|';

        dragon1[R - 17][C + 27] = '/';
        dragon1[R - 17][C + 28] = '.';
        dragon1[R - 17][C + 29] = '\'';
        dragon1[R - 17][C + 33] = '.';
        dragon1[R - 17][C + 34] = '\'';
        dragon1[R - 17][C + 43] = '\\';
        dragon1[R - 17][C + 44] = '_';
        dragon1[R - 17][C + 51] = '.';
        dragon1[R - 17][C + 52] = '|';
        dragon1[R - 17][C + 56] = '\\';
        dragon1[R - 17][C + 60] = '\\';
        dragon1[R - 17][C + 61] = '|';

        dragon1[R - 16][C + 26] = '/';
        dragon1[R - 16][C + 28] = '/';
        dragon1[R - 16][C + 32] = '/';
        dragon1[R - 16][C + 39] = '_';
        dragon1[R - 16][C + 40] = '.';
        dragon1[R - 16][C + 41] = '-';
        dragon1[R - 16][C + 42] = '-';
        dragon1[R - 16][C + 43] = '-';
        dragon1[R - 16][C + 44] = '\'';
        dragon1[R - 16][C + 51] = '\'';
        dragon1[R - 16][C + 52] = '.';
        dragon1[R - 16][C + 55] = ';';
        dragon1[R - 16][C + 58] = '|';
        dragon1[R - 16][C + 59] = '|';

        dragon1[R - 15][C + 25] = '/';
        dragon1[R - 15][C + 26] = '.';
        dragon1[R - 15][C + 27] = '\'';
        dragon1[R - 15][C + 30] = ':';
        dragon1[R - 15][C + 31] = '-';
        dragon1[R - 15][C + 32] = '.';
        dragon1[R - 15][C + 33] = '<';
        dragon1[R - 15][C + 35] = ',';
        dragon1[R - 15][C + 47] = '\'';
        dragon1[R - 15][C + 48] = '.';
        dragon1[R - 15][C + 49] = '\\';
        dragon1[R - 15][C + 51] = '\\';
        dragon1[R - 15][C + 54] = '|';
        dragon1[R - 15][C + 55] = '|';

        dragon1[R - 14][C + 24] = '/';
        dragon1[R - 14][C + 25] = '/';
        dragon1[R - 14][C + 27] = '.';
        dragon1[R - 14][C + 28] = '-';
        dragon1[R - 14][C + 29] = '\'';
        dragon1[R - 14][C + 35] = '\'';
        dragon1[R - 14][C + 36] = '-';
        dragon1[R - 14][C + 37] = '.';
        dragon1[R - 14][C + 38] = '_';
        dragon1[R - 14][C + 39] = '_';
        dragon1[R - 14][C + 42] = '\'';
        dragon1[R - 14][C + 43] = '-';
        dragon1[R - 14][C + 44] = '\'';
        dragon1[R - 14][C + 45] = '-';
        dragon1[R - 14][C + 46] = '\\';
        dragon1[R - 14][C + 47] = '_';
        dragon1[R - 14][C + 54] = '\'';
        dragon1[R - 14][C + 55] = '.';
        dragon1[R - 14][C + 56] = '\\';
        dragon1[R - 14][C + 57] = '/';
        dragon1[R - 14][C + 58] = '_';
        dragon1[R - 14][C + 60] = '\\';
        dragon1[R - 14][C + 61] = '|';

        dragon1[R - 13][C + 23] = '(';
        dragon1[R - 13][C + 25] = '}';
        dragon1[R - 13][C + 26] = ';';
        dragon1[R - 13][C + 27] = '=';
        dragon1[R - 13][C + 28] = '=';
        dragon1[R - 13][C + 29] = '=';
        dragon1[R - 13][C + 30] = '=';
        dragon1[R - 13][C + 31] = '.';
        dragon1[R - 13][C + 32] = '=';
        dragon1[R - 13][C + 33] = '=';
        dragon1[R - 13][C + 34] = '=';
        dragon1[R - 13][C + 35] = '-';
        dragon1[R - 13][C + 36] = '=';
        dragon1[R - 13][C + 37] = '=';
        dragon1[R - 13][C + 38] = '=';
        dragon1[R - 13][C + 39] = '\'';
        dragon1[R - 13][C + 48] = '\'';
        dragon1[R - 13][C + 49] = '.';
        dragon1[R - 13][C + 54] = '.';
        dragon1[R - 13][C + 57] = '\\';
        dragon1[R - 13][C + 58] = '\\';
        dragon1[R - 13][C + 59] = ':';
        dragon1[R - 13][C + 61] = '\\';

        dragon1[R - 12][C + 24] = '\\';
        dragon1[R - 12][C + 25] = '\\';
        dragon1[R - 12][C + 27] = '\'';
        dragon1[R - 12][C + 28] = '.';
        dragon1[R - 12][C + 29] = '_';
        dragon1[R - 12][C + 38] = '/';
        dragon1[R - 12][C + 49] = ':';
        dragon1[R - 12][C + 53] = ',';
        dragon1[R - 12][C + 54] = '\'';
        dragon1[R - 12][C + 58] = ')';
        dragon1[R - 12][C + 59] = '\\';
        dragon1[R - 12][C + 60] = '_';
        dragon1[R - 12][C + 62] = '\\';

        dragon1[R - 11][C + 25] = '\\';
        dragon1[R - 11][C + 26] = '\\';
        dragon1[R - 11][C + 30] = '\'';
        dragon1[R - 11][C + 31] = '-';
        dragon1[R - 11][C + 32] = '-';
        dragon1[R - 11][C + 33] = '-';
        dragon1[R - 11][C + 34] = '-';
        dragon1[R - 11][C + 35] = '-';
        dragon1[R - 11][C + 36] = '-';
        dragon1[R - 11][C + 37] = '/';
        dragon1[R - 11][C + 50] = '\\';
        dragon1[R - 11][C + 52] = '.';
        dragon1[R - 11][C + 57] = '/';
        dragon1[R - 11][C + 61] = ')';
        dragon1[R - 11][C + 62] = '/';

        dragon1[R - 10][C + 26] = '\\';
        dragon1[R - 10][C + 27] = '|';
        dragon1[R - 10][C + 36] = '_';
        dragon1[R - 10][C + 37] = '|';
        dragon1[R - 10][C + 51] = ')';
        dragon1[R - 10][C + 52] = 'Y';
        dragon1[R - 10][C + 57] = '|';
        dragon1[R - 10][C + 61] = '/';

        dragon1[R - 9][C + 27] = '\\';
        dragon1[R - 9][C + 28] = '\\';
        dragon1[R - 9][C + 35] = '\\';
        dragon1[R - 9][C + 49] = '.';
        dragon1[R - 9][C + 50] = '\'';
        dragon1[R - 9][C + 51] = ',';
        dragon1[R - 9][C + 52] = '\'';
        dragon1[R - 9][C + 56] = '/';
        dragon1[R - 9][C + 59] = ',';
        dragon1[R - 9][C + 60] = '/';

        dragon1[R - 8][C + 28] = '\\';
        dragon1[R - 8][C + 29] = '\\';
        dragon1[R - 8][C + 34] = '_';
        dragon1[R - 8][C + 35] = '/';
        dragon1[R - 8][C + 48] = '/';
        dragon1[R - 8][C + 54] = '_';
        dragon1[R - 8][C + 55] = '/';

        dragon1[R - 7][C + 29] = '\\';
        dragon1[R - 7][C + 30] = '\\';
        dragon1[R - 7][C + 34] = '\\';
        dragon1[R - 7][C + 46] = '.';
        dragon1[R - 7][C + 47] = '\'';
        dragon1[R - 7][C + 52] = '.';
        dragon1[R - 7][C + 53] = '\'';

        dragon1[R - 6][C + 30] = '\'';
        dragon1[R - 6][C + 31] = '|';
        dragon1[R - 6][C + 33] = '\'';
        dragon1[R - 6][C + 34] = '1';
        dragon1[R - 6][C + 45] = '/';
        dragon1[R - 6][C + 50] = '.';
        dragon1[R - 6][C + 51] = '\'';

        dragon1[R - 5][C + 32] = '\'';
        dragon1[R - 5][C + 33] = '.';
        dragon1[R - 5][C + 35] = '\\';
        dragon1[R - 5][C + 44] = '|';
        dragon1[R - 5][C + 45] = ':';
        dragon1[R - 5][C + 50] = '/';

        dragon1[R - 4][C + 34] = '\\';
        dragon1[R - 4][C + 36] = '|';
        dragon1[R - 4][C + 44] = '/';
        dragon1[R - 4][C + 45] = '\'';
        dragon1[R - 4][C + 46] = ',';
        dragon1[R - 4][C + 48] = '.';
        dragon1[R - 4][C + 49] = '\'';

        dragon1[R - 3][C + 35] = '\\';
        dragon1[R - 3][C + 36] = '(';
        dragon1[R - 3][C + 43] = '(';
        dragon1[R - 3][C + 45] = ';';
        dragon1[R - 3][C + 46] = 'z';
        dragon1[R - 3][C + 47] = '\'';

        dragon1[R - 2][C + 36] = '\\';
        dragon1[R - 2][C + 37] = ':';
        dragon1[R - 2][C + 44] = '\\';
        dragon1[R - 2][C + 46] = '\'';
        dragon1[R - 2][C + 47] = '(';
        dragon1[R - 2][C + 48] = '_';

        dragon1[R - 1][C + 37] = '\\';
        dragon1[R - 1][C + 38] = ',';
        dragon1[R - 1][C + 44] = '\'';
        dragon1[R - 1][C + 45] = '.';
        dragon1[R - 1][C + 47] = '\'';
        dragon1[R - 1][C + 48] = '-';
        dragon1[R - 1][C + 49] = '.';
        dragon1[R - 1][C + 50] = '_';
        dragon1[R - 1][C + 51] = '_';
        dragon1[R - 1][C + 52] = '_';

        dragon1[R - 0][C + 27] = 's';
        dragon1[R - 0][C + 28] = 'n';
        dragon1[R - 0][C + 29] = 'd';
        dragon1[R - 0][C + 49] = '\'';
        dragon1[R - 0][C + 50] = '-';
        dragon1[R - 0][C + 51] = '\'';
        dragon1[R - 0][C + 53] = '-';
        dragon1[R - 0][C + 54] = '.';
        dragon1[R - 0][C + 55] = '\\';
    }
}
void DrawBoss(char Boss[][mapC], int R, int C, int dir)
{
    Boss[R - 49][C + 0] = '\\';
    Boss[R - 49][C + 1] = '/';
    Boss[R - 48][C + 40] = '.';
    Boss[R - 48][C + 41] = '-';
    Boss[R - 48][C + 42] = '\'';
    Boss[R - 48][C + 43] = '.';
    Boss[R - 48][C + 44] = '\'';
    Boss[R - 48][C + 45] = '`';
    Boss[R - 48][C + 46] = ')';
    Boss[R - 47][C + 37] = '.';
    Boss[R - 47][C + 38] = '-';
    Boss[R - 47][C + 39] = '\'';
    Boss[R - 47][C + 41] = '.';
    Boss[R - 47][C + 42] = '\'';
    Boss[R - 46][C + 15] = '.';
    Boss[R - 46][C + 34] = '.';
    Boss[R - 46][C + 35] = '-';
    Boss[R - 46][C + 36] = '\'';
    Boss[R - 46][C + 42] = '`';
    Boss[R - 46][C + 43] = '-';
    Boss[R - 46][C + 44] = '.';
    Boss[R - 46][C + 55] = '_';
    Boss[R - 46][C + 56] = '_';
    Boss[R - 46][C + 57] = '\\';
    Boss[R - 46][C + 58] = '/';
    Boss[R - 45][C + 16] = '\\';
    Boss[R - 45][C + 17] = '.';
    Boss[R - 45][C + 22] = '.';
    Boss[R - 45][C + 25] = '|';
    Boss[R - 45][C + 26] = ',';
    Boss[R - 45][C + 30] = '_';
    Boss[R - 45][C + 31] = '.';
    Boss[R - 45][C + 32] = '-';
    Boss[R - 45][C + 33] = '\'';
    Boss[R - 45][C + 41] = '-';
    Boss[R - 45][C + 42] = ':';
    Boss[R - 45][C + 43] = '`';
    Boss[R - 45][C + 44] = '`';
    Boss[R - 45][C + 45] = '`';
    Boss[R - 45][C + 46] = '`';
    Boss[R - 45][C + 47] = ')';
    Boss[R - 45][C + 51] = '_';
    Boss[R - 45][C + 52] = '.';
    Boss[R - 45][C + 53] = '-';
    Boss[R - 45][C + 54] = '\'';
    Boss[R - 45][C + 55] = '.';
    Boss[R - 45][C + 56] = '\'';
    Boss[R - 45][C + 57] = '`';
    Boss[R - 45][C + 58] = '`';
    Boss[R - 45][C + 59] = ')';
    Boss[R - 44][C + 17] = '\\';
    Boss[R - 44][C + 18] = '`';
    Boss[R - 44][C + 19] = '.';
    Boss[R - 44][C + 22] = '|';
    Boss[R - 44][C + 23] = '\\';
    Boss[R - 44][C + 25] = '|';
    Boss[R - 44][C + 27] = '\\';
    Boss[R - 44][C + 28] = '.';
    Boss[R - 44][C + 29] = '-';
    Boss[R - 44][C + 30] = '_';
    Boss[R - 44][C + 31] = '.';
    Boss[R - 44][C + 43] = '`';
    Boss[R - 44][C + 44] = '.';
    Boss[R - 44][C + 45] = '_';
    Boss[R - 44][C + 47] = '_';
    Boss[R - 44][C + 48] = '.';
    Boss[R - 44][C + 49] = '-';
    Boss[R - 44][C + 50] = '\'';
    Boss[R - 44][C + 52] = '.';
    Boss[R - 44][C + 53] = '\'';
    Boss[R - 44][C + 54] = '`';
    Boss[R - 43][C + 16] = '_';
    Boss[R - 43][C + 17] = '_';
    Boss[R - 43][C + 18] = ')';
    Boss[R - 43][C + 20] = ')';
    Boss[R - 43][C + 21] = '_';
    Boss[R - 43][C + 22] = '_';
    Boss[R - 43][C + 23] = '\\';
    Boss[R - 43][C + 25] = '|';
    Boss[R - 43][C + 26] = '!';
    Boss[R - 43][C + 28] = ')';
    Boss[R - 43][C + 29] = '/';
    Boss[R - 43][C + 31] = '\\';
    Boss[R - 43][C + 32] = '_';
    Boss[R - 43][C + 33] = '.';
    Boss[R - 43][C + 44] = '_';
    Boss[R - 43][C + 45] = '.';
    Boss[R - 43][C + 46] = '-';
    Boss[R - 43][C + 47] = '\'';
    Boss[R - 43][C + 54] = '`';
    Boss[R - 43][C + 55] = '.';
    Boss[R - 42][C + 12] = '_';
    Boss[R - 42][C + 13] = '.';
    Boss[R - 42][C + 14] = '-';
    Boss[R - 42][C + 15] = '\'';
    Boss[R - 42][C + 16] = '_';
    Boss[R - 42][C + 17] = '_';
    Boss[R - 42][C + 18] = '`';
    Boss[R - 42][C + 19] = '-';
    Boss[R - 42][C + 20] = '\'';
    Boss[R - 42][C + 22] = '=';
    Boss[R - 42][C + 23] = '`';
    Boss[R - 42][C + 24] = ':';
    Boss[R - 42][C + 25] = '\'';
    Boss[R - 42][C + 27] = '/';
    Boss[R - 42][C + 28] = '.';
    Boss[R - 42][C + 29] = '\'';
    Boss[R - 42][C + 31] = '/';
    Boss[R - 42][C + 33] = '|';
    Boss[R - 42][C + 40] = '_';
    Boss[R - 42][C + 41] = '.';
    Boss[R - 42][C + 42] = '-';
    Boss[R - 42][C + 43] = '\'';
    Boss[R - 42][C + 50] = '-';
    Boss[R - 42][C + 51] = ':';
    Boss[R - 42][C + 52] = '`';
    Boss[R - 42][C + 53] = '`';
    Boss[R - 42][C + 54] = '`';
    Boss[R - 42][C + 55] = '`';
    Boss[R - 42][C + 56] = '`';
    Boss[R - 42][C + 57] = ')';
    Boss[R - 41][C + 6] = '_';
    Boss[R - 41][C + 7] = '_';
    Boss[R - 41][C + 8] = '.';
    Boss[R - 41][C + 9] = '-';
    Boss[R - 41][C + 10] = '-';
    Boss[R - 41][C + 11] = '\'';
    Boss[R - 41][C + 13] = '(';
    Boss[R - 41][C + 15] = '(';
    Boss[R - 41][C + 16] = '@';
    Boss[R - 41][C + 17] = '>';
    Boss[R - 41][C + 19] = ')';
    Boss[R - 41][C + 20] = ')';
    Boss[R - 41][C + 23] = '=';
    Boss[R - 41][C + 25] = '\\';
    Boss[R - 41][C + 27] = '^';
    Boss[R - 41][C + 29] = '`';
    Boss[R - 41][C + 30] = '\'';
    Boss[R - 41][C + 31] = '.';
    Boss[R - 41][C + 33] = '|';
    Boss[R - 41][C + 34] = '_';
    Boss[R - 41][C + 35] = '.';
    Boss[R - 41][C + 37] = '.';
    Boss[R - 41][C + 38] = '-';
    Boss[R - 41][C + 39] = '\'';
    Boss[R - 41][C + 51] = '`';
    Boss[R - 41][C + 52] = '.';
    Boss[R - 40][C + 5] = ':';
    Boss[R - 40][C + 7] = '@';
    Boss[R - 40][C + 15] = '`';
    Boss[R - 40][C + 16] = '^';
    Boss[R - 40][C + 17] = '^';
    Boss[R - 40][C + 18] = '^';
    Boss[R - 40][C + 23] = '=';
    Boss[R - 40][C + 24] = '=';
    Boss[R - 40][C + 26] = '\\';
    Boss[R - 40][C + 28] = '^';
    Boss[R - 40][C + 32] = '`';
    Boss[R - 40][C + 33] = '.';
    Boss[R - 40][C + 35] = '|';
    Boss[R - 40][C + 36] = '<';
    Boss[R - 40][C + 53] = '`';
    Boss[R - 40][C + 54] = '.';
    Boss[R - 39][C + 5] = 'V';
    Boss[R - 39][C + 6] = 'v';
    Boss[R - 39][C + 7] = 'v';
    Boss[R - 39][C + 8] = 'v';
    Boss[R - 39][C + 9] = 'v';
    Boss[R - 39][C + 10] = 'v';
    Boss[R - 39][C + 11] = 'v';
    Boss[R - 39][C + 12] = 'v';
    Boss[R - 39][C + 13] = 'V';
    Boss[R - 39][C + 14] = 'v';
    Boss[R - 39][C + 15] = 'v';
    Boss[R - 39][C + 16] = 'v';
    Boss[R - 39][C + 17] = 'v';
    Boss[R - 39][C + 18] = ')';
    Boss[R - 39][C + 23] = '=';
    Boss[R - 39][C + 26] = ';';
    Boss[R - 39][C + 30] = '^';
    Boss[R - 39][C + 33] = ';';
    Boss[R - 39][C + 34] = '_';
    Boss[R - 39][C + 35] = '/';
    Boss[R - 39][C + 37] = ':';
    Boss[R - 39][C + 49] = '-';
    Boss[R - 39][C + 50] = ':';
    Boss[R - 39][C + 51] = '`';
    Boss[R - 39][C + 52] = '`';
    Boss[R - 39][C + 53] = '`';
    Boss[R - 39][C + 54] = '`';
    Boss[R - 39][C + 55] = '`';
    Boss[R - 39][C + 56] = '`';
    Boss[R - 39][C + 57] = ')';
    Boss[R - 38][C + 7] = '(';
    Boss[R - 38][C + 8] = '^';
    Boss[R - 38][C + 9] = '^';
    Boss[R - 38][C + 10] = '^';
    Boss[R - 38][C + 11] = '^';
    Boss[R - 38][C + 12] = '^';
    Boss[R - 38][C + 13] = '^';
    Boss[R - 38][C + 14] = '^';
    Boss[R - 38][C + 15] = '^';
    Boss[R - 38][C + 16] = '^';
    Boss[R - 38][C + 17] = '^';
    Boss[R - 38][C + 18] = '=';
    Boss[R - 38][C + 21] = '=';
    Boss[R - 38][C + 22] = '=';
    Boss[R - 38][C + 26] = '|';
    Boss[R - 38][C + 33] = ';';
    Boss[R - 38][C + 35] = '\\';
    Boss[R - 38][C + 36] = '.';
    Boss[R - 38][C + 38] = ':';
    Boss[R - 38][C + 51] = '`';
    Boss[R - 38][C + 52] = '.';
    Boss[R - 37][C + 4] = '(';
    Boss[R - 37][C + 5] = '(';
    Boss[R - 37][C + 8] = '`';
    Boss[R - 37][C + 9] = '-';
    Boss[R - 37][C + 10] = '-';
    Boss[R - 37][C + 11] = '-';
    Boss[R - 37][C + 12] = '-';
    Boss[R - 37][C + 13] = '-';
    Boss[R - 37][C + 14] = '-';
    Boss[R - 37][C + 15] = '-';
    Boss[R - 37][C + 16] = '-';
    Boss[R - 37][C + 17] = '-';
    Boss[R - 37][C + 18] = '-';
    Boss[R - 37][C + 19] = '-';
    Boss[R - 37][C + 20] = '.';
    Boss[R - 37][C + 23] = '=';
    Boss[R - 37][C + 24] = '=';
    Boss[R - 37][C + 26] = '|';
    Boss[R - 37][C + 29] = '^';
    Boss[R - 37][C + 33] = ';';
    Boss[R - 37][C + 34] = '_';
    Boss[R - 37][C + 35] = '/';
    Boss[R - 37][C + 39] = ':';
    Boss[R - 37][C + 53] = '`';
    Boss[R - 37][C + 54] = '.';
    Boss[R - 36][C + 4] = '/';
    Boss[R - 36][C + 5] = '\\';
    Boss[R - 36][C + 19] = '/';
    Boss[R - 36][C + 20] = '=';
    Boss[R - 36][C + 21] = '=';
    Boss[R - 36][C + 25] = '/';
    Boss[R - 36][C + 33] = ':';
    Boss[R - 36][C + 35] = '\\';
    Boss[R - 36][C + 36] = '.';
    Boss[R - 36][C + 39] = ':';
    Boss[R - 36][C + 45] = '_';
    Boss[R - 36][C + 46] = '.';
    Boss[R - 36][C + 47] = '.';
    Boss[R - 36][C + 48] = '-';
    Boss[R - 36][C + 49] = '-';
    Boss[R - 36][C + 50] = '`';
    Boss[R - 36][C + 51] = '`';
    Boss[R - 36][C + 52] = '`';
    Boss[R - 36][C + 53] = '`';
    Boss[R - 36][C + 54] = '`';
    Boss[R - 36][C + 55] = '`';
    Boss[R - 36][C + 56] = ')';
    Boss[R - 35][C + 2] = '_';
    Boss[R - 35][C + 3] = '_';
    Boss[R - 35][C + 4] = '\\';
    Boss[R - 35][C + 6] = '\\';
    Boss[R - 35][C + 7] = '_';
    Boss[R - 35][C + 18] = ';';
    Boss[R - 35][C + 20] = '=';
    Boss[R - 35][C + 21] = '=';
    Boss[R - 35][C + 24] = '/';
    Boss[R - 35][C + 27] = '^';
    Boss[R - 35][C + 33] = ':';
    Boss[R - 35][C + 34] = '_';
    Boss[R - 35][C + 35] = '/';
    Boss[R - 35][C + 39] = ':';
    Boss[R - 35][C + 46] = '`';
    Boss[R - 35][C + 47] = '.';
    Boss[R - 34][C + 0] = '>';
    Boss[R - 34][C + 1] = '<';
    Boss[R - 34][C + 2] = '_';
    Boss[R - 34][C + 3] = '_';
    Boss[R - 34][C + 7] = '_';
    Boss[R - 34][C + 8] = '`';
    Boss[R - 34][C + 9] = '`';
    Boss[R - 34][C + 10] = '`';
    Boss[R - 34][C + 11] = '-';
    Boss[R - 34][C + 12] = '-';
    Boss[R - 34][C + 13] = '-';
    Boss[R - 34][C + 14] = '.';
    Boss[R - 34][C + 15] = '.';
    Boss[R - 34][C + 16] = '_';
    Boss[R - 34][C + 17] = '/';
    Boss[R - 34][C + 19] = '=';
    Boss[R - 34][C + 20] = '=';
    Boss[R - 34][C + 21] = '=';
    Boss[R - 34][C + 22] = '=';
    Boss[R - 34][C + 23] = '/';
    Boss[R - 34][C + 31] = '^';
    Boss[R - 34][C + 33] = ':';
    Boss[R - 34][C + 35] = '\\';
    Boss[R - 34][C + 36] = '.';
    Boss[R - 34][C + 38] = ':';
    Boss[R - 34][C + 48] = '`';
    Boss[R - 34][C + 49] = '.';
    Boss[R - 33][C + 4] = '/';
    Boss[R - 33][C + 6] = '/';
    Boss[R - 33][C + 8] = '`';
    Boss[R - 33][C + 9] = '.';
    Boss[R - 33][C + 10] = '_';
    Boss[R - 33][C + 13] = '^';
    Boss[R - 33][C + 16] = ';';
    Boss[R - 33][C + 17] = '=';
    Boss[R - 33][C + 18] = '=';
    Boss[R - 33][C + 22] = '/';
    Boss[R - 33][C + 25] = '^';
    Boss[R - 33][C + 34] = ':';
    Boss[R - 33][C + 35] = '/';
    Boss[R - 33][C + 37] = '.';
    Boss[R - 33][C + 50] = '`';
    Boss[R - 33][C + 51] = '.';
    Boss[R - 32][C + 4] = '\\';
    Boss[R - 32][C + 5] = '/';
    Boss[R - 32][C + 7] = '(';
    Boss[R - 32][C + 8] = '(';
    Boss[R - 32][C + 11] = '`';
    Boss[R - 32][C + 12] = '.';
    Boss[R - 32][C + 13] = '_';
    Boss[R - 32][C + 15] = '/';
    Boss[R - 32][C + 17] = '=';
    Boss[R - 32][C + 18] = '=';
    Boss[R - 32][C + 19] = '=';
    Boss[R - 32][C + 21] = '/';
    Boss[R - 32][C + 29] = '^';
    Boss[R - 32][C + 34] = '`';
    Boss[R - 32][C + 35] = '.';
    Boss[R - 32][C + 36] = '\'';
    Boss[R - 32][C + 44] = '_';
    Boss[R - 32][C + 45] = '.';
    Boss[R - 32][C + 46] = '-';
    Boss[R - 32][C + 47] = '-';
    Boss[R - 32][C + 48] = '`';
    Boss[R - 32][C + 49] = '`';
    Boss[R - 32][C + 50] = '`';
    Boss[R - 32][C + 51] = '`';
    Boss[R - 32][C + 52] = '`';
    Boss[R - 32][C + 53] = ')';
    Boss[R - 31][C + 4] = '(';
    Boss[R - 31][C + 5] = '(';
    Boss[R - 31][C + 7] = '/';
    Boss[R - 31][C + 8] = '\\';
    Boss[R - 31][C + 14] = ';';
    Boss[R - 31][C + 15] = '=';
    Boss[R - 31][C + 16] = '=';
    Boss[R - 31][C + 17] = '=';
    Boss[R - 31][C + 20] = '/';
    Boss[R - 31][C + 27] = '^';
    Boss[R - 31][C + 33] = '.';
    Boss[R - 31][C + 34] = '\'';
    Boss[R - 31][C + 43] = '`';
    Boss[R - 31][C + 44] = '.';
    Boss[R - 30][C + 5] = '_';
    Boss[R - 30][C + 6] = '_';
    Boss[R - 30][C + 7] = '\\';
    Boss[R - 30][C + 9] = '\\';
    Boss[R - 30][C + 10] = '_';
    Boss[R - 30][C + 13] = ':';
    Boss[R - 30][C + 15] = '=';
    Boss[R - 30][C + 16] = '=';
    Boss[R - 30][C + 17] = '=';
    Boss[R - 30][C + 19] = '|';
    Boss[R - 30][C + 21] = '^';
    Boss[R - 30][C + 23] = '/';
    Boss[R - 30][C + 45] = '`';
    Boss[R - 30][C + 46] = '.';
    Boss[R - 29][C + 2] = '>';
    Boss[R - 29][C + 3] = '>';
    Boss[R - 29][C + 4] = '<';
    Boss[R - 29][C + 5] = '_';
    Boss[R - 29][C + 6] = '_';
    Boss[R - 29][C + 10] = '_';
    Boss[R - 29][C + 11] = '`';
    Boss[R - 29][C + 12] = '`';
    Boss[R - 29][C + 13] = '-';
    Boss[R - 29][C + 14] = '-';
    Boss[R - 29][C + 15] = '.';
    Boss[R - 29][C + 16] = '.';
    Boss[R - 29][C + 17] = '.';
    Boss[R - 29][C + 18] = '_';
    Boss[R - 29][C + 19] = '_';
    Boss[R - 29][C + 20] = '.';
    Boss[R - 29][C + 21] = '-';
    Boss[R - 29][C + 22] = '\'';
    Boss[R - 29][C + 26] = '^';
    Boss[R - 29][C + 29] = '/';
    Boss[R - 29][C + 32] = '^';
    Boss[R - 29][C + 47] = '`';
    Boss[R - 29][C + 48] = '.';
    Boss[R - 28][C + 7] = '/';
    Boss[R - 28][C + 9] = '/';
    Boss[R - 28][C + 11] = '`';
    Boss[R - 28][C + 12] = '.';
    Boss[R - 28][C + 13] = '_';
    Boss[R - 28][C + 22] = '^';
    Boss[R - 28][C + 27] = '.';
    Boss[R - 28][C + 28] = '\'';
    Boss[R - 28][C + 43] = '.';
    Boss[R - 28][C + 44] = '-';
    Boss[R - 28][C + 45] = '-';
    Boss[R - 28][C + 46] = '`';
    Boss[R - 28][C + 47] = '`';
    Boss[R - 28][C + 48] = '`';
    Boss[R - 28][C + 49] = '`';
    Boss[R - 28][C + 50] = '`';
    Boss[R - 28][C + 51] = ')';
    Boss[R - 28][C + 57] = '.';
    Boss[R - 28][C + 58] = '-';
    Boss[R - 28][C + 59] = '-';
    Boss[R - 28][C + 60] = '.';
    Boss[R - 28][C + 61] = '.';
    Boss[R - 27][C + 7] = '\\';
    Boss[R - 27][C + 8] = '/';
    Boss[R - 27][C + 12] = ':';
    Boss[R - 27][C + 13] = '=';
    Boss[R - 27][C + 14] = '`';
    Boss[R - 27][C + 15] = '-';
    Boss[R - 27][C + 16] = '-';
    Boss[R - 27][C + 17] = '.';
    Boss[R - 27][C + 18] = '.';
    Boss[R - 27][C + 19] = '.';
    Boss[R - 27][C + 20] = '_';
    Boss[R - 27][C + 21] = '_';
    Boss[R - 27][C + 22] = '_';
    Boss[R - 27][C + 23] = '_';
    Boss[R - 27][C + 24] = '.';
    Boss[R - 27][C + 25] = '-';
    Boss[R - 27][C + 26] = '\'';
    Boss[R - 27][C + 29] = '^';
    Boss[R - 27][C + 35] = '.';
    Boss[R - 27][C + 36] = '_';
    Boss[R - 27][C + 37] = '_';
    Boss[R - 27][C + 38] = '_';
    Boss[R - 27][C + 39] = '.';
    Boss[R - 27][C + 40] = '-';
    Boss[R - 27][C + 41] = '\'';
    Boss[R - 27][C + 42] = '|';
    Boss[R - 27][C + 55] = '.';
    Boss[R - 27][C + 56] = '\'';
    Boss[R - 27][C + 58] = '.';
    Boss[R - 27][C + 59] = '-';
    Boss[R - 27][C + 60] = '-';
    Boss[R - 27][C + 61] = '.';
    Boss[R - 27][C + 62] = '`';
    Boss[R - 27][C + 63] = '.';
    Boss[R - 27][C + 67] = '(';
    Boss[R - 26][C + 6] = '(';
    Boss[R - 26][C + 7] = '(';
    Boss[R - 26][C + 12] = '|';
    Boss[R - 26][C + 14] = '=';
    Boss[R - 26][C + 15] = '=';
    Boss[R - 26][C + 16] = '=';
    Boss[R - 26][C + 21] = '\\';
    Boss[R - 26][C + 40] = '`';
    Boss[R - 26][C + 41] = '.';
    Boss[R - 26][C + 42] = '|';
    Boss[R - 26][C + 43] = '_';
    Boss[R - 26][C + 44] = '_';
    Boss[R - 26][C + 45] = '.';
    Boss[R - 26][C + 55] = ';';
    Boss[R - 26][C + 57] = '^';
    Boss[R - 26][C + 58] = ':';
    Boss[R - 26][C + 62] = '`';
    Boss[R - 26][C + 63] = '.';
    Boss[R - 26][C + 64] = '\'';
    Boss[R - 26][C + 68] = ')';
    Boss[R - 25][C + 13] = ':';
    Boss[R - 25][C + 16] = '=';
    Boss[R - 25][C + 17] = '=';
    Boss[R - 25][C + 18] = '=';
    Boss[R - 25][C + 19] = '=';
    Boss[R - 25][C + 22] = '\\';
    Boss[R - 25][C + 25] = '^';
    Boss[R - 25][C + 32] = '^';
    Boss[R - 25][C + 42] = '`';
    Boss[R - 25][C + 43] = '.';
    Boss[R - 25][C + 45] = '|';
    Boss[R - 25][C + 56] = ';';
    Boss[R - 25][C + 59] = '`';
    Boss[R - 25][C + 60] = ';';
    Boss[R - 25][C + 64] = '`';
    Boss[R - 25][C + 65] = '.';
    Boss[R - 25][C + 66] = '.';
    Boss[R - 25][C + 67] = '/';
    Boss[R - 25][C + 68] = '_';
    Boss[R - 25][C + 69] = '_';
    Boss[R - 24][C + 11] = '.';
    Boss[R - 24][C + 12] = '-';
    Boss[R - 24][C + 13] = '\'';
    Boss[R - 24][C + 14] = '\\';
    Boss[R - 24][C + 15] = '=';
    Boss[R - 24][C + 16] = '=';
    Boss[R - 24][C + 17] = '=';
    Boss[R - 24][C + 18] = '=';
    Boss[R - 24][C + 23] = '\\';
    Boss[R - 24][C + 28] = '.';
    Boss[R - 24][C + 36] = '^';
    Boss[R - 24][C + 43] = '`';
    Boss[R - 24][C + 44] = '.';
    Boss[R - 24][C + 45] = '|';
    Boss[R - 24][C + 46] = '_';
    Boss[R - 24][C + 47] = '_';
    Boss[R - 24][C + 48] = '_';
    Boss[R - 24][C + 49] = '.';
    Boss[R - 24][C + 57] = ';';
    Boss[R - 24][C + 58] = '^';
    Boss[R - 24][C + 61] = '`';
    Boss[R - 24][C + 62] = ';';
    Boss[R - 24][C + 70] = '\\';
    Boss[R - 23][C + 8] = '.';
    Boss[R - 23][C + 9] = '-';
    Boss[R - 23][C + 10] = '\'';
    Boss[R - 23][C + 15] = ':';
    Boss[R - 23][C + 18] = '=';
    Boss[R - 23][C + 19] = '=';
    Boss[R - 23][C + 20] = '=';
    Boss[R - 23][C + 24] = '\\';
    Boss[R - 23][C + 25] = '.';
    Boss[R - 23][C + 26] = '-';
    Boss[R - 23][C + 27] = '\'';
    Boss[R - 23][C + 42] = '^';
    Boss[R - 23][C + 45] = '`';
    Boss[R - 23][C + 46] = '.';
    Boss[R - 23][C + 49] = '|';
    Boss[R - 23][C + 58] = ';';
    Boss[R - 23][C + 61] = '^';
    Boss[R - 23][C + 63] = '`';
    Boss[R - 23][C + 64] = ';';
    Boss[R - 23][C + 71] = ')';
    Boss[R - 22][C + 5] = '.';
    Boss[R - 22][C + 6] = '-';
    Boss[R - 22][C + 7] = '\'';
    Boss[R - 22][C + 12] = '^';
    Boss[R - 22][C + 16] = '\\';
    Boss[R - 22][C + 17] = '=';
    Boss[R - 22][C + 18] = '=';
    Boss[R - 22][C + 19] = '=';
    Boss[R - 22][C + 20] = '=';
    Boss[R - 22][C + 22] = '.';
    Boss[R - 22][C + 23] = '-';
    Boss[R - 22][C + 24] = '\'';
    Boss[R - 22][C + 34] = '^';
    Boss[R - 22][C + 47] = '`';
    Boss[R - 22][C + 48] = '.';
    Boss[R - 22][C + 49] = '|';
    Boss[R - 22][C + 50] = '_';
    Boss[R - 22][C + 51] = '_';
    Boss[R - 22][C + 52] = '_';
    Boss[R - 22][C + 53] = '.';
    Boss[R - 22][C + 59] = ';';
    Boss[R - 22][C + 65] = ';';
    Boss[R - 22][C + 70] = '(';
    Boss[R - 21][C + 2] = '.';
    Boss[R - 21][C + 3] = '-';
    Boss[R - 21][C + 4] = '\'';
    Boss[R - 21][C + 14] = '^';
    Boss[R - 21][C + 17] = ':';
    Boss[R - 21][C + 18] = '=';
    Boss[R - 21][C + 19] = '.';
    Boss[R - 21][C + 20] = '-';
    Boss[R - 21][C + 21] = '\'';
    Boss[R - 21][C + 39] = '^';
    Boss[R - 21][C + 48] = '`';
    Boss[R - 21][C + 49] = '.';
    Boss[R - 21][C + 53] = '|';
    Boss[R - 21][C + 60] = ';';
    Boss[R - 21][C + 66] = ';';
    Boss[R - 20][C + 0] = '.';
    Boss[R - 20][C + 1] = '\'';
    Boss[R - 20][C + 8] = '^';
    Boss[R - 20][C + 16] = '.';
    Boss[R - 20][C + 17] = '-';
    Boss[R - 20][C + 18] = '\'';
    Boss[R - 20][C + 29] = '^';
    Boss[R - 20][C + 45] = '^';
    Boss[R - 20][C + 50] = ';';
    Boss[R - 20][C + 51] = '_';
    Boss[R - 20][C + 52] = '/';
    Boss[R - 20][C + 53] = '_';
    Boss[R - 20][C + 54] = '_';
    Boss[R - 20][C + 55] = '.';
    Boss[R - 20][C + 60] = ';';
    Boss[R - 20][C + 63] = '^';
    Boss[R - 20][C + 67] = ';';
    Boss[R - 19][C + 0] = ':';
    Boss[R - 19][C + 2] = '^';
    Boss[R - 19][C + 11] = '^';
    Boss[R - 19][C + 13] = '.';
    Boss[R - 19][C + 14] = '-';
    Boss[R - 19][C + 15] = '\'';
    Boss[R - 19][C + 21] = '^';
    Boss[R - 19][C + 41] = '^';
    Boss[R - 19][C + 45] = ';';
    Boss[R - 19][C + 51] = ';';
    Boss[R - 19][C + 55] = '|';
    Boss[R - 19][C + 60] = ';';
    Boss[R - 19][C + 68] = ';';
    Boss[R - 18][C + 0] = ':';
    Boss[R - 18][C + 5] = '^';
    Boss[R - 18][C + 10] = '.';
    Boss[R - 18][C + 11] = '-';
    Boss[R - 18][C + 12] = '\'';
    Boss[R - 18][C + 17] = '^';
    Boss[R - 18][C + 28] = '^';
    Boss[R - 18][C + 35] = '^';
    Boss[R - 18][C + 41] = '_';
    Boss[R - 18][C + 42] = '.';
    Boss[R - 18][C + 43] = '-';
    Boss[R - 18][C + 44] = '\'';
    Boss[R - 18][C + 49] = '^';
    Boss[R - 18][C + 52] = ';';
    Boss[R - 18][C + 53] = '_';
    Boss[R - 18][C + 54] = '/';
    Boss[R - 18][C + 59] = ';';
    Boss[R - 18][C + 61] = '^';
    Boss[R - 18][C + 68] = ';';
    Boss[R - 17][C + 0] = ':';
    Boss[R - 17][C + 3] = '^';
    Boss[R - 17][C + 8] = '.';
    Boss[R - 17][C + 9] = '\'';
    Boss[R - 17][C + 37] = '_';
    Boss[R - 17][C + 38] = '.';
    Boss[R - 17][C + 39] = '-';
    Boss[R - 17][C + 40] = '"';
    Boss[R - 17][C + 45] = '^';
    Boss[R - 17][C + 52] = ';';
    Boss[R - 17][C + 54] = '\\';
    Boss[R - 17][C + 55] = '.';
    Boss[R - 17][C + 58] = ';';
    Boss[R - 17][C + 65] = '^';
    Boss[R - 17][C + 68] = ';';
    Boss[R - 16][C + 1] = '`';
    Boss[R - 16][C + 2] = '.';
    Boss[R - 16][C + 6] = '^';
    Boss[R - 16][C + 8] = ':';
    Boss[R - 16][C + 12] = '^';
    Boss[R - 16][C + 22] = '^';
    Boss[R - 16][C + 30] = '^';
    Boss[R - 16][C + 31] = '_';
    Boss[R - 16][C + 32] = '_';
    Boss[R - 16][C + 33] = '.';
    Boss[R - 16][C + 34] = '-';
    Boss[R - 16][C + 35] = '-';
    Boss[R - 16][C + 36] = '"';
    Boss[R - 16][C + 52] = ';';
    Boss[R - 16][C + 53] = '_';
    Boss[R - 16][C + 54] = '/';
    Boss[R - 16][C + 57] = ';';
    Boss[R - 16][C + 68] = ';';
    Boss[R - 15][C + 3] = '`';
    Boss[R - 15][C + 4] = '.';
    Boss[R - 15][C + 5] = '^';
    Boss[R - 15][C + 8] = ':';
    Boss[R - 15][C + 25] = '_';
    Boss[R - 15][C + 26] = '_';
    Boss[R - 15][C + 27] = '.';
    Boss[R - 15][C + 28] = '-';
    Boss[R - 15][C + 29] = '-';
    Boss[R - 15][C + 30] = '"';
    Boss[R - 15][C + 31] = '\\';
    Boss[R - 15][C + 41] = '^';
    Boss[R - 15][C + 47] = '^';
    Boss[R - 15][C + 52] = ';';
    Boss[R - 15][C + 54] = '\\';
    Boss[R - 15][C + 56] = ';';
    Boss[R - 15][C + 62] = '^';
    Boss[R - 15][C + 68] = ';';
    Boss[R - 14][C + 5] = '`';
    Boss[R - 14][C + 6] = '-';
    Boss[R - 14][C + 7] = '.';
    Boss[R - 14][C + 8] = ':';
    Boss[R - 14][C + 16] = '^';
    Boss[R - 14][C + 17] = '_';
    Boss[R - 14][C + 18] = '_';
    Boss[R - 14][C + 19] = '_';
    Boss[R - 14][C + 20] = '.';
    Boss[R - 14][C + 21] = '-';
    Boss[R - 14][C + 22] = '-';
    Boss[R - 14][C + 23] = '-';
    Boss[R - 14][C + 24] = '"';
    Boss[R - 14][C + 25] = '\\';
    Boss[R - 14][C + 27] = '=';
    Boss[R - 14][C + 28] = '=';
    Boss[R - 14][C + 29] = '=';
    Boss[R - 14][C + 32] = '\\';
    Boss[R - 14][C + 36] = '^';
    Boss[R - 14][C + 52] = ';';
    Boss[R - 14][C + 53] = '_';
    Boss[R - 14][C + 54] = '/';
    Boss[R - 14][C + 55] = '\'';
    Boss[R - 14][C + 64] = '^';
    Boss[R - 14][C + 67] = ';';
    Boss[R - 13][C + 8] = '`';
    Boss[R - 13][C + 9] = '`';
    Boss[R - 13][C + 10] = '.';
    Boss[R - 13][C + 11] = '^';
    Boss[R - 13][C + 21] = '`';
    Boss[R - 13][C + 22] = '.';
    Boss[R - 13][C + 26] = '`';
    Boss[R - 13][C + 27] = '\\';
    Boss[R - 13][C + 28] = '=';
    Boss[R - 13][C + 29] = '=';
    Boss[R - 13][C + 30] = '=';
    Boss[R - 13][C + 33] = '\\';
    Boss[R - 13][C + 43] = '^';
    Boss[R - 13][C + 49] = '^';
    Boss[R - 13][C + 57] = '^';
    Boss[R - 13][C + 66] = ';';
    Boss[R - 12][C + 11] = '`';
    Boss[R - 12][C + 12] = '.';
    Boss[R - 12][C + 18] = '^';
    Boss[R - 12][C + 23] = '`';
    Boss[R - 12][C + 24] = '.';
    Boss[R - 12][C + 28] = '`';
    Boss[R - 12][C + 29] = '-';
    Boss[R - 12][C + 30] = '.';
    Boss[R - 12][C + 32] = '=';
    Boss[R - 12][C + 33] = '=';
    Boss[R - 12][C + 34] = '\\';
    Boss[R - 12][C + 61] = '^';
    Boss[R - 12][C + 65] = ';';
    Boss[R - 11][C + 12] = '_';
    Boss[R - 11][C + 13] = '`';
    Boss[R - 11][C + 14] = '-';
    Boss[R - 11][C + 15] = '.';
    Boss[R - 11][C + 16] = '_';
    Boss[R - 11][C + 25] = '`';
    Boss[R - 11][C + 26] = '.';
    Boss[R - 11][C + 31] = '`';
    Boss[R - 11][C + 32] = '\\';
    Boss[R - 11][C + 33] = '=';
    Boss[R - 11][C + 35] = '\\';
    Boss[R - 11][C + 40] = '^';
    Boss[R - 11][C + 52] = '^';
    Boss[R - 11][C + 64] = ';';
    Boss[R - 10][C + 4] = '_';
    Boss[R - 10][C + 5] = '_';
    Boss[R - 10][C + 6] = '.';
    Boss[R - 10][C + 7] = '.';
    Boss[R - 10][C + 8] = '-';
    Boss[R - 10][C + 9] = '-';
    Boss[R - 10][C + 10] = '\'';
    Boss[R - 10][C + 11] = '\'';
    Boss[R - 10][C + 16] = '_';
    Boss[R - 10][C + 17] = '`';
    Boss[R - 10][C + 18] = '-';
    Boss[R - 10][C + 19] = '.';
    Boss[R - 10][C + 20] = '_';
    Boss[R - 10][C + 21] = '^';
    Boss[R - 10][C + 27] = '`';
    Boss[R - 10][C + 28] = '.';
    Boss[R - 10][C + 33] = '`';
    Boss[R - 10][C + 34] = '-';
    Boss[R - 10][C + 35] = '.';
    Boss[R - 10][C + 36] = '`';
    Boss[R - 10][C + 37] = '\\';
    Boss[R - 10][C + 47] = '^';
    Boss[R - 10][C + 58] = '^';
    Boss[R - 10][C + 63] = ';';
    Boss[R - 9][C + 3] = '(';
    Boss[R - 9][C + 4] = '-';
    Boss[R - 9][C + 5] = '(';
    Boss[R - 9][C + 6] = '-';
    Boss[R - 9][C + 7] = '(';
    Boss[R - 9][C + 8] = '-';
    Boss[R - 9][C + 9] = '(';
    Boss[R - 9][C + 10] = '-';
    Boss[R - 9][C + 11] = '(';
    Boss[R - 9][C + 12] = '-';
    Boss[R - 9][C + 13] = '-';
    Boss[R - 9][C + 14] = '\'';
    Boss[R - 9][C + 15] = '\'';
    Boss[R - 9][C + 17] = 'j';
    Boss[R - 9][C + 18] = 'g';
    Boss[R - 9][C + 19] = 's';
    Boss[R - 9][C + 21] = '`';
    Boss[R - 9][C + 22] = '-';
    Boss[R - 9][C + 23] = '.';
    Boss[R - 9][C + 24] = '_';
    Boss[R - 9][C + 27] = '^';
    Boss[R - 9][C + 29] = '`';
    Boss[R - 9][C + 30] = '.';
    Boss[R - 9][C + 36] = '`';
    Boss[R - 9][C + 37] = '\\';
    Boss[R - 9][C + 38] = '`';
    Boss[R - 9][C + 39] = '\\';
    Boss[R - 9][C + 54] = '^';
    Boss[R - 9][C + 61] = '.';
    Boss[R - 9][C + 62] = '\'';
    Boss[R - 8][C + 17] = '_';
    Boss[R - 8][C + 18] = '_';
    Boss[R - 8][C + 19] = '.';
    Boss[R - 8][C + 20] = '.';
    Boss[R - 8][C + 21] = '-';
    Boss[R - 8][C + 22] = '-';
    Boss[R - 8][C + 23] = '-';
    Boss[R - 8][C + 24] = '\'';
    Boss[R - 8][C + 25] = '\'';
    Boss[R - 8][C + 31] = '`';
    Boss[R - 8][C + 32] = '.';
    Boss[R - 8][C + 33] = '_';
    Boss[R - 8][C + 39] = '`';
    Boss[R - 8][C + 40] = '-';
    Boss[R - 8][C + 41] = '.';
    Boss[R - 8][C + 43] = '^';
    Boss[R - 8][C + 50] = '^';
    Boss[R - 8][C + 57] = '^';
    Boss[R - 8][C + 59] = '.';
    Boss[R - 8][C + 60] = '\'';
    Boss[R - 7][C + 8] = '_';
    Boss[R - 7][C + 9] = '_';
    Boss[R - 7][C + 10] = '.';
    Boss[R - 7][C + 11] = '.';
    Boss[R - 7][C + 12] = '-';
    Boss[R - 7][C + 13] = '-';
    Boss[R - 7][C + 14] = '-';
    Boss[R - 7][C + 15] = '\'';
    Boss[R - 7][C + 16] = '\'';
    Boss[R - 7][C + 21] = '_';
    Boss[R - 7][C + 22] = '_';
    Boss[R - 7][C + 23] = '_';
    Boss[R - 7][C + 24] = '.';
    Boss[R - 7][C + 25] = '.';
    Boss[R - 7][C + 26] = '.';
    Boss[R - 7][C + 27] = '.';
    Boss[R - 7][C + 28] = '-';
    Boss[R - 7][C + 29] = '-';
    Boss[R - 7][C + 30] = '-';
    Boss[R - 7][C + 31] = '\'';
    Boss[R - 7][C + 32] = '`';
    Boss[R - 7][C + 33] = '-';
    Boss[R - 7][C + 34] = '`';
    Boss[R - 7][C + 35] = ')';
    Boss[R - 7][C + 42] = '`';
    Boss[R - 7][C + 43] = '-';
    Boss[R - 7][C + 44] = '-';
    Boss[R - 7][C + 45] = '-';
    Boss[R - 7][C + 46] = '.';
    Boss[R - 7][C + 47] = '.';
    Boss[R - 7][C + 48] = '.';
    Boss[R - 7][C + 49] = '_';
    Boss[R - 7][C + 50] = '_';
    Boss[R - 7][C + 51] = '_';
    Boss[R - 7][C + 52] = '_';
    Boss[R - 7][C + 53] = '.';
    Boss[R - 7][C + 54] = '.';
    Boss[R - 7][C + 55] = '-';
    Boss[R - 7][C + 56] = '-';
    Boss[R - 7][C + 57] = '-';
    Boss[R - 7][C + 58] = '\'';
    Boss[R - 6][C + 7] = '(';
    Boss[R - 6][C + 8] = '-';
    Boss[R - 6][C + 9] = '(';
    Boss[R - 6][C + 10] = '-';
    Boss[R - 6][C + 11] = '(';
    Boss[R - 6][C + 12] = '-';
    Boss[R - 6][C + 13] = '(';
    Boss[R - 6][C + 14] = '-';
    Boss[R - 6][C + 15] = '(';
    Boss[R - 6][C + 16] = '-';
    Boss[R - 6][C + 17] = '-';
    Boss[R - 6][C + 18] = '-';
    Boss[R - 6][C + 19] = '\'';
    Boss[R - 6][C + 20] = '\'';
    Boss[R - 6][C + 34] = '\'';
}
void breathFire(char Fire[][mapC], int R, int C)
{
    Fire[R - 9][C + 0] = ',';
    Fire[R - 9][C + 1] = '/';
    Fire[R - 9][C + 2] = '|';
    Fire[R - 8][C + 13] = ',';
    Fire[R - 8][C + 14] = '/';
    Fire[R - 8][C + 15] = '/';
    Fire[R - 8][C + 16] = '(';
    Fire[R - 8][C + 17] = '\'';
    Fire[R - 8][C + 18] = '(';
    Fire[R - 7][C + 12] = '(';
    Fire[R - 7][C + 14] = '(';
    Fire[R - 7][C + 16] = '\'';
    Fire[R - 7][C + 17] = ')';
    Fire[R - 7][C + 18] = ')';
    Fire[R - 6][C + 9] = '`';
    Fire[R - 6][C + 10] = '-';
    Fire[R - 6][C + 11] = ')';
    Fire[R - 6][C + 12] = ')';
    Fire[R - 6][C + 14] = ')';
    Fire[R - 6][C + 15] = ')';
    Fire[R - 6][C + 17] = '(';
    Fire[R - 5][C + 8] = ',';
    Fire[R - 5][C + 9] = '/';
    Fire[R - 5][C + 10] = ',';
    Fire[R - 5][C + 11] = '\'';
    Fire[R - 5][C + 12] = '/';
    Fire[R - 5][C + 13] = '/';
    Fire[R - 5][C + 14] = '(';
    Fire[R - 5][C + 16] = '(';
    Fire[R - 4][C + 6] = ',';
    Fire[R - 4][C + 7] = '(';
    Fire[R - 4][C + 9] = '(';
    Fire[R - 4][C + 11] = '(';
    Fire[R - 4][C + 12] = '(';
    Fire[R - 4][C + 13] = ',';
    Fire[R - 4][C + 15] = ')';
    Fire[R - 4][C + 16] = ')';
    Fire[R - 3][C + 4] = '`';
    Fire[R - 3][C + 5] = '~';
    Fire[R - 3][C + 6] = '/';
    Fire[R - 3][C + 9] = ')';
    Fire[R - 3][C + 10] = '`';
    Fire[R - 3][C + 12] = ')';
    Fire[R - 3][C + 14] = ',';
    Fire[R - 3][C + 15] = '/';
    Fire[R - 3][C + 16] = '|';
    Fire[R - 2][C + 2] = '.';
    Fire[R - 2][C + 3] = '_';
    Fire[R - 2][C + 4] = '-';
    Fire[R - 2][C + 5] = '~';
    Fire[R - 2][C + 6] = '/';
    Fire[R - 2][C + 7] = '/';
    Fire[R - 2][C + 8] = '(';
    Fire[R - 2][C + 10] = ')';
    Fire[R - 2][C + 11] = '/';
    Fire[R - 2][C + 13] = ')';
    Fire[R - 2][C + 14] = ')';
    Fire[R - 2][C + 16] = '`';
    Fire[R - 1][C + 3] = ';';
    Fire[R - 1][C + 4] = '\'';
    Fire[R - 1][C + 5] = '(';
    Fire[R - 1][C + 7] = '\'';
    Fire[R - 1][C + 8] = ')';
    Fire[R - 1][C + 9] = '/';
    Fire[R - 1][C + 11] = ',';
    Fire[R - 1][C + 12] = ')';
    Fire[R - 1][C + 13] = '(';
    Fire[R - 0][C + 2] = '\'';
    Fire[R - 0][C + 4] = '\'';
    Fire[R - 0][C + 5] = ')';
    Fire[R - 0][C + 7] = '\'';
    Fire[R - 0][C + 8] = '(';
    Fire[R - 0][C + 10] = '(';
    Fire[R - 0][C + 11] = '/';
}

void groundFire(char Groundfire[][mapC], int R, int C)
{


    Groundfire[R - 3][C + 2] = ',';
    Groundfire[R - 3][C + 3] = '.';
    Groundfire[R - 3][C + 7] = '(';
    Groundfire[R - 3][C + 11] = '.';
    Groundfire[R - 3][C + 18] = ')';
    Groundfire[R - 3][C + 27] = '.';
    Groundfire[R - 3][C + 34] = '"';

    Groundfire[R - 2][C + 3] = '(';
    Groundfire[R - 2][C + 4] = '"';
    Groundfire[R - 2][C + 10] = ')';
    Groundfire[R - 2][C + 13] = ')';
    Groundfire[R - 2][C + 14] = '\'';
    Groundfire[R - 2][C + 20] = ',';
    Groundfire[R - 2][C + 21] = '\'';
    Groundfire[R - 2][C + 30] = ')';
    Groundfire[R - 2][C + 33] = '.';
    Groundfire[R - 2][C + 35] = '(';
    Groundfire[R - 2][C + 36] = '`';
    Groundfire[R - 2][C + 42] = '\'';
    Groundfire[R - 2][C + 43] = '`';

    Groundfire[R - 1][C + 1] = '.';
    Groundfire[R - 1][C + 2] = ';';
    Groundfire[R - 1][C + 4] = ')';
    Groundfire[R - 1][C + 7] = '\'';
    Groundfire[R - 1][C + 9] = '(';
    Groundfire[R - 1][C + 10] = '(';
    Groundfire[R - 1][C + 12] = '(';
    Groundfire[R - 1][C + 13] = '"';
    Groundfire[R - 1][C + 15] = ')';
    Groundfire[R - 1][C + 20] = ';';
    Groundfire[R - 1][C + 21] = '(';
    Groundfire[R - 1][C + 22] = ',';
    Groundfire[R - 1][C + 28] = '(';
    Groundfire[R - 1][C + 29] = '(';
    Groundfire[R - 1][C + 32] = '(';
    Groundfire[R - 1][C + 35] = ';';
    Groundfire[R - 1][C + 36] = ')';
    Groundfire[R - 1][C + 39] = '"';
    Groundfire[R - 1][C + 42] = ')';
    Groundfire[R - 1][C + 43] = '"';

    Groundfire[R - 0][C + 1] = '_';
    Groundfire[R - 0][C + 2] = '"';
    Groundfire[R - 0][C + 3] = '.';
    Groundfire[R - 0][C + 4] = ',';
    Groundfire[R - 0][C + 6] = ',';
    Groundfire[R - 0][C + 7] = '.';
    Groundfire[R - 0][C + 8] = '_';
    Groundfire[R - 0][C + 9] = '\'';
    Groundfire[R - 0][C + 10] = '_';
    Groundfire[R - 0][C + 11] = '.';
    Groundfire[R - 0][C + 12] = ',';
    Groundfire[R - 0][C + 13] = ')';
    Groundfire[R - 0][C + 14] = '_';
    Groundfire[R - 0][C + 15] = '(';
    Groundfire[R - 0][C + 16] = '.';
    Groundfire[R - 0][C + 17] = '.';
    Groundfire[R - 0][C + 18] = ',';
    Groundfire[R - 0][C + 19] = '(';
    Groundfire[R - 0][C + 21] = '.';
    Groundfire[R - 0][C + 23] = ')';
    Groundfire[R - 0][C + 24] = '_';
    Groundfire[R - 0][C + 27] = '_';
    Groundfire[R - 0][C + 28] = '\'';
    Groundfire[R - 0][C + 30] = ')';
    Groundfire[R - 0][C + 31] = '_';
    Groundfire[R - 0][C + 32] = '\'';
    Groundfire[R - 0][C + 33] = ')';
    Groundfire[R - 0][C + 35] = '(';
    Groundfire[R - 0][C + 36] = '.';
    Groundfire[R - 0][C + 38] = '_';
    Groundfire[R - 0][C + 39] = '.';
    Groundfire[R - 0][C + 40] = '.';
    Groundfire[R - 0][C + 41] = '(';
    Groundfire[R - 0][C + 43] = '\'';
    Groundfire[R - 0][C + 44] = '.';
    Groundfire[R - 0][C + 45] = '.';
}


void DrawDoor(char Door[][mapC], int R, int C, int  dir)
{
    if (dir == 0)
    {
        Door[R - 19][C + 0] = '_';
        Door[R - 19][C + 1] = '_';
        Door[R - 19][C + 2] = '_';
        Door[R - 19][C + 3] = '_';
        Door[R - 19][C + 4] = '_';
        Door[R - 19][C + 5] = '_';
        Door[R - 19][C + 6] = '_';
        Door[R - 19][C + 7] = '_';
        Door[R - 19][C + 8] = '_';
        Door[R - 19][C + 9] = '_';
        Door[R - 19][C + 10] = '_';
        Door[R - 19][C + 11] = '_';
        Door[R - 19][C + 12] = '_';
        Door[R - 19][C + 13] = '_';

        Door[R - 18][C + 0] = '|';
        Door[R - 18][C + 1] = '\\';
        Door[R - 18][C + 3] = '_';
        Door[R - 18][C + 4] = '_';
        Door[R - 18][C + 5] = '_';
        Door[R - 18][C + 6] = '_';
        Door[R - 18][C + 7] = '_';
        Door[R - 18][C + 8] = '_';
        Door[R - 18][C + 9] = '_';
        Door[R - 18][C + 10] = '_';
        Door[R - 18][C + 11] = '_';
        Door[R - 18][C + 12] = '_';
        Door[R - 18][C + 13] = '_';
        Door[R - 18][C + 15] = '/';
        Door[R - 18][C + 16] = '|';

        Door[R - 17][C + 0] = '|';
        Door[R - 17][C + 2] = '|';
        Door[R - 17][C + 5] = '_';
        Door[R - 17][C + 7] = '_';
        Door[R - 17][C + 9] = '_';
        Door[R - 17][C + 11] = '_';
        Door[R - 17][C + 14] = '|';
        Door[R - 17][C + 16] = '|';

        Door[R - 16][C + 0] = '|';
        Door[R - 16][C + 2] = '|';
        Door[R - 16][C + 4] = '|';
        Door[R - 16][C + 6] = '|';
        Door[R - 16][C + 8] = '|';
        Door[R - 16][C + 10] = '|';
        Door[R - 16][C + 12] = '|';
        Door[R - 16][C + 14] = '|';
        Door[R - 16][C + 16] = '|';

        Door[R - 15][C + 0] = '|';
        Door[R - 15][C + 2] = '|';
        Door[R - 15][C + 4] = '|';
        Door[R - 15][C + 5] = '-';
        Door[R - 15][C + 6] = '+';
        Door[R - 15][C + 7] = '-';
        Door[R - 15][C + 8] = '+';
        Door[R - 15][C + 9] = '-';
        Door[R - 15][C + 10] = '+';
        Door[R - 15][C + 11] = '-';
        Door[R - 15][C + 12] = '|';
        Door[R - 15][C + 14] = '|';
        Door[R - 15][C + 16] = '|';

        Door[R - 14][C + 0] = '|';
        Door[R - 14][C + 2] = '|';
        Door[R - 14][C + 4] = '|';
        Door[R - 14][C + 5] = '-';
        Door[R - 14][C + 6] = '+';
        Door[R - 14][C + 7] = '-';
        Door[R - 14][C + 8] = '+';
        Door[R - 14][C + 9] = '=';
        Door[R - 14][C + 10] = '+';
        Door[R - 14][C + 11] = '%';
        Door[R - 14][C + 12] = '|';
        Door[R - 14][C + 14] = '|';
        Door[R - 14][C + 16] = '|';

        Door[R - 13][C + 0] = '|';
        Door[R - 13][C + 2] = '|';
        Door[R - 13][C + 4] = '|';
        Door[R - 13][C + 5] = '_';
        Door[R - 13][C + 6] = '|';
        Door[R - 13][C + 7] = '_';
        Door[R - 13][C + 8] = '|';
        Door[R - 13][C + 9] = '_';
        Door[R - 13][C + 10] = '|';
        Door[R - 13][C + 11] = '_';
        Door[R - 13][C + 12] = '|';
        Door[R - 13][C + 14] = '|';
        Door[R - 13][C + 16] = '|';

        Door[R - 12][C + 0] = '|';
        Door[R - 12][C + 2] = '|';
        Door[R - 12][C + 7] = '_';
        Door[R - 12][C + 8] = '_';
        Door[R - 12][C + 9] = '_';
        Door[R - 12][C + 14] = '|';
        Door[R - 12][C + 16] = '|';

        Door[R - 11][C + 0] = '|';
        Door[R - 11][C + 2] = '|';
        Door[R - 11][C + 6] = '[';
        Door[R - 11][C + 7] = '_';
        Door[R - 11][C + 8] = '_';
        Door[R - 11][C + 9] = '_';
        Door[R - 11][C + 10] = ']';
        Door[R - 11][C + 12] = '(';
        Door[R - 11][C + 13] = ')';
        Door[R - 11][C + 14] = '|';
        Door[R - 11][C + 16] = '|';

        Door[R - 9][C + 0] = '|';
        Door[R - 9][C + 2] = '|';
        Door[R - 9][C + 12] = '|';
        Door[R - 9][C + 13] = '|';
        Door[R - 9][C + 14] = '|';
        Door[R - 9][C + 16] = '|';

        Door[R - 8][C + 0] = '|';
        Door[R - 8][C + 2] = '|';
        Door[R - 8][C + 12] = '(';
        Door[R - 8][C + 13] = ')';
        Door[R - 8][C + 14] = '|';
        Door[R - 8][C + 16] = '|';

        Door[R - 7][C + 0] = '|';
        Door[R - 7][C + 2] = '|';
        Door[R - 7][C + 14] = '|';
        Door[R - 7][C + 16] = '|';

        Door[R - 6][C + 0] = '|';
        Door[R - 6][C + 2] = '|';
        Door[R - 6][C + 14] = '|';
        Door[R - 6][C + 16] = '|';

        Door[R - 5][C + 0] = '|';
        Door[R - 5][C + 2] = '|';
        Door[R - 5][C + 14] = '|';
        Door[R - 5][C + 16] = '|';

        Door[R - 4][C + 0] = '|';
        Door[R - 4][C + 1] = '_';
        Door[R - 4][C + 2] = '|';
        Door[R - 4][C + 3] = '_';
        Door[R - 4][C + 4] = '_';
        Door[R - 4][C + 5] = '_';
        Door[R - 4][C + 6] = '_';
        Door[R - 4][C + 7] = '_';
        Door[R - 4][C + 8] = '_';
        Door[R - 4][C + 9] = '_';
        Door[R - 4][C + 10] = '_';
        Door[R - 4][C + 11] = '_';
        Door[R - 4][C + 12] = '_';
        Door[R - 4][C + 13] = '_';
        Door[R - 4][C + 14] = '|';
        Door[R - 4][C + 15] = '_';
        Door[R - 4][C + 16] = '|';

        Door[R - 4][C + 18] = 'e';
        Door[R - 4][C + 19] = 'j';
        Door[R - 4][C + 20] = 'm';
    }
    else
    {
        Door[R - 19][C + 0] = '_';
        Door[R - 19][C + 1] = '_';
        Door[R - 19][C + 2] = '_';
        Door[R - 19][C + 3] = '_';
        Door[R - 19][C + 4] = '_';
        Door[R - 19][C + 5] = '_';
        Door[R - 19][C + 6] = '_';
        Door[R - 19][C + 7] = '_';
        Door[R - 19][C + 8] = '_';
        Door[R - 19][C + 9] = '_';
        Door[R - 19][C + 10] = '_';
        Door[R - 19][C + 11] = '_';
        Door[R - 19][C + 12] = '_';
        Door[R - 19][C + 13] = '_';
        Door[R - 18][C + 0] = '|';
        Door[R - 18][C + 1] = '\\';
        Door[R - 18][C + 3] = '_';
        Door[R - 18][C + 4] = '_';
        Door[R - 18][C + 5] = '_';
        Door[R - 18][C + 6] = '_';
        Door[R - 18][C + 7] = '_';
        Door[R - 18][C + 8] = '_';
        Door[R - 18][C + 9] = '_';
        Door[R - 18][C + 10] = '_';
        Door[R - 18][C + 11] = '_';
        Door[R - 18][C + 12] = '_';
        Door[R - 18][C + 13] = '_';
        Door[R - 18][C + 15] = '/';
        Door[R - 18][C + 16] = '|';
        Door[R - 17][C + 0] = '|';
        Door[R - 17][C + 2] = '|';
        Door[R - 17][C + 5] = '/';
        Door[R - 17][C + 6] = '|';
        Door[R - 17][C + 7] = ',';
        Door[R - 17][C + 8] = '|';
        Door[R - 17][C + 10] = '|';
        Door[R - 17][C + 14] = '|';
        Door[R - 17][C + 16] = '|';
        Door[R - 16][C + 0] = '|';
        Door[R - 16][C + 2] = '|';
        Door[R - 16][C + 4] = '|';
        Door[R - 16][C + 5] = ',';
        Door[R - 16][C + 6] = 'x';
        Door[R - 16][C + 7] = ',';
        Door[R - 16][C + 8] = '|';
        Door[R - 16][C + 10] = '|';
        Door[R - 16][C + 14] = '|';
        Door[R - 16][C + 16] = '|';
        Door[R - 15][C + 0] = '|';
        Door[R - 15][C + 2] = '|';
        Door[R - 15][C + 4] = '|';
        Door[R - 15][C + 5] = ',';
        Door[R - 15][C + 6] = 'x';
        Door[R - 15][C + 7] = ',';
        Door[R - 15][C + 8] = '\'';
        Door[R - 15][C + 10] = '|';
        Door[R - 15][C + 14] = '|';
        Door[R - 15][C + 16] = '|';
        Door[R - 14][C + 0] = '|';
        Door[R - 14][C + 2] = '|';
        Door[R - 14][C + 4] = '|';
        Door[R - 14][C + 5] = ',';
        Door[R - 14][C + 6] = 'x';
        Door[R - 14][C + 10] = ',';
        Door[R - 14][C + 14] = '|';
        Door[R - 14][C + 16] = '|';
        Door[R - 13][C + 0] = '|';
        Door[R - 13][C + 2] = '|';
        Door[R - 13][C + 4] = '|';
        Door[R - 13][C + 5] = '/';
        Door[R - 13][C + 10] = '|';
        Door[R - 13][C + 11] = '%';
        Door[R - 13][C + 12] = '=';
        Door[R - 13][C + 13] = '=';
        Door[R - 13][C + 14] = '|';
        Door[R - 13][C + 16] = '|';
        Door[R - 12][C + 0] = '|';
        Door[R - 12][C + 2] = '|';
        Door[R - 12][C + 7] = '/';
        Door[R - 12][C + 8] = ']';
        Door[R - 12][C + 10] = ',';
        Door[R - 12][C + 14] = '|';
        Door[R - 12][C + 16] = '|';
        Door[R - 11][C + 0] = '|';
        Door[R - 11][C + 2] = '|';
        Door[R - 11][C + 6] = '[';
        Door[R - 11][C + 7] = '/';
        Door[R - 11][C + 9] = '(';
        Door[R - 11][C + 10] = ')';
        Door[R - 11][C + 14] = '|';
        Door[R - 11][C + 16] = '|';
        Door[R - 10][C + 0] = '|';
        Door[R - 10][C + 2] = '|';
        Door[R - 10][C + 10] = '|';
        Door[R - 10][C + 14] = '|';
        Door[R - 10][C + 16] = '|';
        Door[R - 9][C + 0] = '|';
        Door[R - 9][C + 2] = '|';
        Door[R - 9][C + 10] = '|';
        Door[R - 9][C + 14] = '|';
        Door[R - 9][C + 16] = '|';
        Door[R - 8][C + 0] = '|';
        Door[R - 8][C + 2] = '|';
        Door[R - 8][C + 10] = '|';
        Door[R - 8][C + 14] = '|';
        Door[R - 8][C + 16] = '|';
        Door[R - 7][C + 0] = '|';
        Door[R - 7][C + 2] = '|';
        Door[R - 7][C + 9] = ',';
        Door[R - 7][C + 10] = '\'';
        Door[R - 7][C + 14] = '|';
        Door[R - 7][C + 16] = '|';
        Door[R - 6][C + 0] = '|';
        Door[R - 6][C + 2] = '|';
        Door[R - 6][C + 6] = ',';
        Door[R - 6][C + 7] = '\'';
        Door[R - 6][C + 14] = '|';
        Door[R - 6][C + 16] = '|';
        Door[R - 5][C + 0] = '|';
        Door[R - 5][C + 1] = '_';
        Door[R - 5][C + 2] = '|';
        Door[R - 5][C + 3] = ',';
        Door[R - 5][C + 4] = '\'';
        Door[R - 5][C + 5] = '_';
        Door[R - 5][C + 6] = '_';
        Door[R - 5][C + 7] = '_';
        Door[R - 5][C + 8] = '_';
        Door[R - 5][C + 9] = '_';
        Door[R - 5][C + 10] = '_';
        Door[R - 5][C + 11] = '_';
        Door[R - 5][C + 12] = '_';
        Door[R - 5][C + 13] = '_';
        Door[R - 5][C + 14] = '|';
        Door[R - 5][C + 15] = '_';
        Door[R - 5][C + 16] = '|';
        Door[R - 5][C + 18] = 'e';
        Door[R - 5][C + 19] = 'j';
        Door[R - 5][C + 20] = 'm';
    }
}
void MoveDoor(Enmey& E, int rDoor, int cDoor, int& dirDoor, char X[][mapC], int& ctTimeDoor, int& ctTimeDoor1, int& RH, int& CH)
{
    if (E.healthy <= 0)
    {
        ctTimeDoor1++;
        DrawDoor(X, rDoor, cDoor, dirDoor);
        if (ctTimeDoor1 >= 10)
        {
            dirDoor = 1;
            ctTimeDoor++;
            DrawDoor(X, rDoor, cDoor, dirDoor);
            if (ctTimeDoor <= 10)
            {

                if (RH >= mapR - 4 && (CH >= 505 && CH <= 510))
                {
                    RH = mapR - 11;
                    CH = 755;
                }
                DrawDoor(X, mapR - 6, 750, dirDoor);
            }
        }
    }
}
void DrawDiamond(char Diamond[][mapC], int R, int C)
{
    Diamond[R - 2][C + 1] = '_';
    Diamond[R - 2][C + 2] = '_';
    Diamond[R - 2][C + 3] = '_';

    Diamond[R - 1][C + 0] = '/';
    Diamond[R - 1][C + 1] = '_';
    Diamond[R - 1][C + 2] = '|';
    Diamond[R - 1][C + 3] = '_';
    Diamond[R - 1][C + 4] = '\\';

    Diamond[R - 0][C + 1] = '\'';
    Diamond[R - 0][C + 2] = '.';
    Diamond[R - 0][C + 3] = '\'';
}

struct Diamond
{
    int RD, CD;
    int alive = 1;
};

void isHeroDead(int& RH, int& CH, int& ctPowerHero, Diamond D[])
{
    if (ctPowerHero > 0) return;

    int pos = -1;
    if (ctPowerHero <= 0)
    {
        for (int i = 0; i < 5; i++)
        {
            if (!D[i].alive)
            {
                pos = i;
            }
        }
        if (pos != -1)
        {
            RH = D[pos].RD;
            CH = D[pos].CD;
        }
        ctPowerHero = 8;

    }

}
int isDiamondInRanage(int RH, int CH, Diamond& D)
{
    if (D.alive)
    {
        int dx = RH - D.RD;
        if (dx < 0)dx = -dx;
        int dy = CH - D.CD;
        if (dy < 0)dy = -dy;

        if (dy < 8 && dx < 4)
        {
            D.alive = 0;
            return 1;
        }
    }
    return 0;
}
void UpdateElephant(char X[][mapC], Enmey& E, int& isEnmeyDead, int& ctPowerHero)
{
    if (E.healthy > 0)
    {
        MoveElephant(E.RE, E.CE, E.dir);
        DrawElephant(X, E.RE, E.CE, E.dir);
    }
    else
    {
        if (E.healthy <= 0 && isEnmeyDead == 0) isEnmeyDead = 1;
        DrawTile(X, mapR - 20, 3, 120, 125);
        DrawGrave(X, E.RE - 4, E.CE);
    }
}


void UpdateFox(char X[][mapC], Enmey& E)
{
    if (E.healthy > 0)
    {
        DrawFox(X, E.RE, E.CE, E.dir);
    }
    else
    {
        DrawGrave(X, E.RE - 13, E.CE);
    }
}



struct FallingWeb
{
    int r, c;
    int active;
    int life;
};
FallingWeb webs[5];

void DrawCobweb(char cobweb[][mapC], int R, int C)
{
    cobweb[R - 9][C + 5] = '\\';
    cobweb[R - 9][C + 6] = '_';
    cobweb[R - 9][C + 7] = '_';
    cobweb[R - 9][C + 8] = '_';
    cobweb[R - 9][C + 9] = '_';
    cobweb[R - 9][C + 10] = '_';
    cobweb[R - 9][C + 11] = '_';
    cobweb[R - 9][C + 12] = '_';
    cobweb[R - 9][C + 13] = '/';

    cobweb[R - 8][C + 1] = '`';
    cobweb[R - 8][C + 2] = '.';
    cobweb[R - 8][C + 3] = ',';
    cobweb[R - 8][C + 4] = '-';
    cobweb[R - 8][C + 5] = '\'';
    cobweb[R - 8][C + 6] = '\\';
    cobweb[R - 8][C + 7] = '_';
    cobweb[R - 8][C + 8] = '_';
    cobweb[R - 8][C + 9] = '_';
    cobweb[R - 8][C + 10] = '_';
    cobweb[R - 8][C + 11] = '_';
    cobweb[R - 8][C + 12] = '/';
    cobweb[R - 8][C + 13] = '`';
    cobweb[R - 8][C + 14] = '-';
    cobweb[R - 8][C + 15] = '.';
    cobweb[R - 8][C + 16] = ',';
    cobweb[R - 8][C + 17] = '\'';

    cobweb[R - 7][C + 2] = '/';
    cobweb[R - 7][C + 3] = '`';
    cobweb[R - 7][C + 4] = '.';
    cobweb[R - 7][C + 5] = '.';
    cobweb[R - 7][C + 6] = '\'';
    cobweb[R - 7][C + 7] = '\\';
    cobweb[R - 7][C + 9] = '_';
    cobweb[R - 7][C + 11] = '/';
    cobweb[R - 7][C + 12] = '`';
    cobweb[R - 7][C + 13] = '.';
    cobweb[R - 7][C + 14] = ',';
    cobweb[R - 7][C + 15] = '\'';
    cobweb[R - 7][C + 16] = '\\';

    cobweb[R - 6][C + 1] = '/';
    cobweb[R - 6][C + 4] = '/';
    cobweb[R - 6][C + 5] = '`';
    cobweb[R - 6][C + 6] = '.';
    cobweb[R - 6][C + 7] = ',';
    cobweb[R - 6][C + 8] = '\'';
    cobweb[R - 6][C + 10] = '`';
    cobweb[R - 6][C + 11] = '.';
    cobweb[R - 6][C + 12] = ',';
    cobweb[R - 6][C + 13] = '\'';
    cobweb[R - 6][C + 14] = '\\';
    cobweb[R - 6][C + 17] = '\\';

    cobweb[R - 5][C + 0] = '/';
    cobweb[R - 5][C + 1] = '_';
    cobweb[R - 5][C + 2] = '_';
    cobweb[R - 5][C + 3] = '/';
    cobweb[R - 5][C + 4] = '_';
    cobweb[R - 5][C + 5] = '_';
    cobweb[R - 5][C + 6] = '/';
    cobweb[R - 5][C + 12] = '\\';
    cobweb[R - 5][C + 13] = '_';
    cobweb[R - 5][C + 14] = '_';
    cobweb[R - 5][C + 15] = '\\';
    cobweb[R - 5][C + 16] = '_';
    cobweb[R - 5][C + 17] = '_';
    cobweb[R - 5][C + 18] = '\\';
    cobweb[R - 5][C + 19] = '_';
    cobweb[R - 5][C + 20] = '_';

    cobweb[R - 4][C + 0] = '\\';
    cobweb[R - 4][C + 3] = '\\';
    cobweb[R - 4][C + 6] = '\\';
    cobweb[R - 4][C + 12] = '/';
    cobweb[R - 4][C + 15] = '/';
    cobweb[R - 4][C + 18] = '/';

    cobweb[R - 3][C + 1] = '\\';
    cobweb[R - 3][C + 4] = '\\';
    cobweb[R - 3][C + 5] = ',';
    cobweb[R - 3][C + 6] = '\'';
    cobweb[R - 3][C + 7] = '`';
    cobweb[R - 3][C + 8] = '.';
    cobweb[R - 3][C + 9] = '_';
    cobweb[R - 3][C + 10] = ',';
    cobweb[R - 3][C + 11] = '\'';
    cobweb[R - 3][C + 12] = '`';
    cobweb[R - 3][C + 13] = '.';
    cobweb[R - 3][C + 14] = '/';
    cobweb[R - 3][C + 17] = '/';

    cobweb[R - 2][C + 2] = '\\';
    cobweb[R - 2][C + 3] = ',';
    cobweb[R - 2][C + 4] = '\'';
    cobweb[R - 2][C + 5] = '`';
    cobweb[R - 2][C + 6] = '.';
    cobweb[R - 2][C + 7] = '/';
    cobweb[R - 2][C + 8] = '_';
    cobweb[R - 2][C + 9] = '_';
    cobweb[R - 2][C + 10] = '_';
    cobweb[R - 2][C + 11] = '\\';
    cobweb[R - 2][C + 12] = ',';
    cobweb[R - 2][C + 13] = '\'';
    cobweb[R - 2][C + 14] = '`';
    cobweb[R - 2][C + 15] = '.';
    cobweb[R - 2][C + 16] = '/';

    cobweb[R - 1][C + 1] = ',';
    cobweb[R - 1][C + 2] = '\'';
    cobweb[R - 1][C + 3] = '`';
    cobweb[R - 1][C + 4] = '-';
    cobweb[R - 1][C + 5] = '.';
    cobweb[R - 1][C + 6] = '/';
    cobweb[R - 1][C + 7] = '_';
    cobweb[R - 1][C + 8] = '_';
    cobweb[R - 1][C + 9] = '_';
    cobweb[R - 1][C + 10] = '_';
    cobweb[R - 1][C + 11] = '_';
    cobweb[R - 1][C + 12] = '\\';
    cobweb[R - 1][C + 13] = ',';
    cobweb[R - 1][C + 14] = '-';
    cobweb[R - 1][C + 15] = '\'';
    cobweb[R - 1][C + 16] = '`';
    cobweb[R - 1][C + 17] = '.';

    cobweb[R + 0][C + 5] = '/';
    cobweb[R + 0][C + 13] = '\\';
}

void InitWebs()
{
    for (int i = 0; i < 5; i++)
    {
        webs[i].active = 0;
        webs[i].r = webs[i].c = 0;
        webs[i].life = 0;
    }
}


int FireOneWeb(int startR, int startC)
{
    for (int i = 0; i < 5; i++)
    {
        if (!webs[i].active)
        {
            webs[i].active = 1;
            webs[i].r = startR;
            webs[i].c = startC;
            webs[i].life = 0;
            return 1;
        }
    }
    return 0;
}

void UpdateFallingWebs(char X[][mapC])
{
    const int STUCK_TIME = 40;
    const int FALL_SPEED = 1;

    for (int i = 0; i < 5; i++)
    {
        if (!webs[i].active) continue;

        int r = webs[i].r;
        int c = webs[i].c;


        if (r <= 1 || r >= mapR - 2 || c <= 1 || c >= mapC - 2)
        {
            webs[i].active = 0;
            continue;
        }

        if (webs[i].life == 0)
        {
            for (int s = 0; s < FALL_SPEED; s++)
            {
                int nr = webs[i].r + 1;

                if (nr < mapR - 1 && X[nr][webs[i].c] == ' ')
                {
                    webs[i].r = nr;
                }
                else
                {

                    webs[i].life = STUCK_TIME;
                    break;
                }
            }


            if (webs[i].life == 0)
            {
                X[webs[i].r][webs[i].c] = '|';
                if (webs[i].r - 1 >= 0) X[webs[i].r - 1][webs[i].c] = '|';
            }
        }


        if (webs[i].life > 0)
        {
            int drawR = webs[i].r;
            int drawC = webs[i].c - 6;


            if (drawR - 9 <= 1 || drawC <= 1 || drawC + 20 >= mapC - 2)
            {
                webs[i].active = 0;
                continue;
            }

            DrawCobweb(X, drawR, drawC);

            webs[i].life--;
            if (webs[i].life <= 0)
                webs[i].active = 0;
        }
    }
}


int checkIsHeroNearSbider(Enmey& E, int RH, int CH)
{
    int dx = E.CE - CH;
    if (dx < 0) dx = -dx;
    return (dx <= 50);
}
void MoveSpider(char X[][mapC], Enmey& E)
{
    if (E.dir == 1)
    {
        if (E.CE < 650)
        {
            E.CE += 7;
        }
        else
            E.dir = -1;
    }
    else
    {
        if (E.CE > 550)
        {
            E.CE -= 7;
        }
        else
            E.dir = 1;
    }
}
void UpdateSpider(char X[][mapC], Enmey E[], int& RH, int& CH)
{
    int ind = 2;
    if (E[ind].healthy > 0)
    {
        MoveSpider(X, E[ind]);
        DrawSpider(X, E[ind].RE, E[ind].CE, E[ind].dir);
        if (checkIsHeroNearSbider(E[ind], RH, CH))
        {
            E[ind].ctTime++;

            if (E[ind].ctTime > 10)
            {
                int startR = E[ind].RE - 15;
                int startC = E[ind].CE + 12;

                FireOneWeb(startR, startC);
                E[ind].healthy--;

                E[ind].ctTime = 0;
            }
        }
        else
        {
            E[ind].ctTime = 0;
        }
    }

}

int IsHeroOnStuckWeb(int RH, int CH)
{
    int heroLeft = CH;
    int heroRight = CH + 15;
    int heroFeet = RH;

    for (int i = 0; i < 5; i++)
    {
        if (!webs[i].active) continue;
        if (webs[i].life <= 0) continue;

        int drawR = webs[i].r;
        int drawC = webs[i].c - 6;

        int webTop = drawR - 1;
        int webBottom = drawR;
        int webLeft = drawC;
        int webRight = drawC + 20;

        if (heroFeet >= webTop && heroFeet <= webBottom &&
            heroRight >= webLeft && heroLeft <= webRight)
        {
            return 1;
        }
    }
    return 0;
}

void UpdateWebDamageOnHero(int RH, int CH, int& ctPowerHero, int& ctWebDamage)
{
    if (IsHeroOnStuckWeb(RH, CH))
    {
        ctWebDamage++;

        if (ctWebDamage >= 10)
        {
            ctPowerHero -= 1;
            if (ctPowerHero < 0) ctPowerHero = 0;
            ctWebDamage = 0;
        }
    }
    else
    {
        ctWebDamage = 0;
    }
}


void UpdateDragon(char X[][mapC], Enmey& E, int& RH, int& CH, int& ctPowerHero)
{
    if (E.healthy > 0)
    {
        MoveDragon(RH, CH, E.dir);
        DrawDragon(X, E.RE, E.CE, E.dir);

        if (E.dir != 1)
        {
            if (E.ctFullTime <= 2)
            {

                if (E.ctFullTime >= 2)
                {
                    groundFire(X, mapR - 3, 530);
                    ctPowerHero -= 3;
                    if (ctPowerHero <= 0) ctPowerHero = 0;
                    return;
                }
                E.ctTime++;
                if (E.ctTime >= 10)
                {
                    breathFire(X, E.RE - 10, E.CE - 3);
                    if (E.ctTime >= 20)
                    {
                        E.ctFullTime++;
                        E.ctTime = 0;
                        ctPowerHero -= 2;
                        if (ctPowerHero <= 0) ctPowerHero = 0;
                    }
                }
            }
        }
    }
    else
    {
        DrawGrave(X, E.RE + 1, E.CE);
    }
}


void UpdateBoss(char X[][mapC], Enmey& E)
{
    if (E.healthy > 0)
    {
        DrawBoss(X, E.RE, E.CE, E.dir);
    }
    else
    {
        DrawGrave(X, E.RE - 6, E.CE);
    }

}


void UpdateHeron(char X[][mapC], Enmey E[], int& RH, int& CH, int& ctPowerHero)
{
    if (E[3].healthy > 0)
    {
        dangerNear(X, E[3], RH, CH, ctPowerHero);
        DrawHeron(X, E[3].RE, E[3].CE, E[3].dir);
    }
    else
    {
        DrawGrave(X, E[3].RE - 9, E[3].CE);
    }

}


void DrawSpaceship(char Spaceship[][mapC], int R, int C)
{
    Spaceship[R - 16][C + 16] = '_';
    Spaceship[R - 16][C + 17] = '_';
    Spaceship[R - 16][C + 18] = '_';
    Spaceship[R - 16][C + 19] = '_';
    Spaceship[R - 16][C + 20] = '_';

    Spaceship[R - 15][C + 13] = ',';
    Spaceship[R - 15][C + 14] = '-';
    Spaceship[R - 15][C + 15] = '"';
    Spaceship[R - 15][C + 21] = '"';
    Spaceship[R - 15][C + 22] = '-';
    Spaceship[R - 15][C + 23] = '.';

    Spaceship[R - 14][C + 12] = '/';
    Spaceship[R - 14][C + 14] = 'o';
    Spaceship[R - 14][C + 22] = 'o';
    Spaceship[R - 14][C + 24] = '\\';

    Spaceship[R - 13][C + 11] = '/';
    Spaceship[R - 13][C + 15] = '\\';
    Spaceship[R - 13][C + 21] = '/';
    Spaceship[R - 13][C + 25] = '\\';

    Spaceship[R - 12][C + 10] = '/';
    Spaceship[R - 12][C + 16] = ')';
    Spaceship[R - 12][C + 17] = '-';
    Spaceship[R - 12][C + 18] = '"';
    Spaceship[R - 12][C + 19] = '-';
    Spaceship[R - 12][C + 20] = '(';
    Spaceship[R - 12][C + 26] = '\\';

    Spaceship[R - 11][C + 9] = '/';
    Spaceship[R - 11][C + 15] = '(';
    Spaceship[R - 11][C + 17] = '6';
    Spaceship[R - 11][C + 19] = '6';
    Spaceship[R - 11][C + 21] = ')';
    Spaceship[R - 11][C + 27] = '\\';

    Spaceship[R - 10][C + 8] = '/';
    Spaceship[R - 10][C + 16] = '\\';
    Spaceship[R - 10][C + 18] = '"';
    Spaceship[R - 10][C + 20] = '/';
    Spaceship[R - 10][C + 28] = '\\';

    Spaceship[R - 9][C + 7] = '/';
    Spaceship[R - 9][C + 17] = ')';
    Spaceship[R - 9][C + 18] = '=';
    Spaceship[R - 9][C + 19] = '(';
    Spaceship[R - 9][C + 29] = '\\';

    Spaceship[R - 8][C + 6] = '/';
    Spaceship[R - 8][C + 10] = 'o';
    Spaceship[R - 8][C + 14] = '.';
    Spaceship[R - 8][C + 15] = '-';
    Spaceship[R - 8][C + 16] = '-';
    Spaceship[R - 8][C + 17] = '"';
    Spaceship[R - 8][C + 18] = '-';
    Spaceship[R - 8][C + 19] = '"';
    Spaceship[R - 8][C + 20] = '-';
    Spaceship[R - 8][C + 21] = '-';
    Spaceship[R - 8][C + 22] = '.';
    Spaceship[R - 8][C + 26] = 'o';
    Spaceship[R - 8][C + 30] = '\\';

    Spaceship[R - 7][C + 5] = '/';
    Spaceship[R - 7][C + 10] = 'I';
    Spaceship[R - 7][C + 13] = '/';
    Spaceship[R - 7][C + 16] = '-';
    Spaceship[R - 7][C + 20] = '-';
    Spaceship[R - 7][C + 23] = '\\';
    Spaceship[R - 7][C + 26] = 'I';
    Spaceship[R - 7][C + 31] = '\\';

    Spaceship[R - 6][C + 1] = '.';
    Spaceship[R - 6][C + 2] = '-';
    Spaceship[R - 6][C + 3] = '-';
    Spaceship[R - 6][C + 4] = '(';
    Spaceship[R - 6][C + 9] = '(';
    Spaceship[R - 6][C + 10] = '_';
    Spaceship[R - 6][C + 11] = '}';
    Spaceship[R - 6][C + 12] = 'y';
    Spaceship[R - 6][C + 13] = '/';
    Spaceship[R - 6][C + 14] = '\\';
    Spaceship[R - 6][C + 22] = '/';
    Spaceship[R - 6][C + 23] = '\\';
    Spaceship[R - 6][C + 24] = 'y';
    Spaceship[R - 6][C + 25] = '{';
    Spaceship[R - 6][C + 26] = '_';
    Spaceship[R - 6][C + 27] = ')';
    Spaceship[R - 6][C + 32] = ')';
    Spaceship[R - 6][C + 33] = '-';
    Spaceship[R - 6][C + 34] = '-';
    Spaceship[R - 6][C + 35] = '.';

    Spaceship[R - 5][C + 0] = '(';
    Spaceship[R - 5][C + 5] = '"';
    Spaceship[R - 5][C + 6] = '.';
    Spaceship[R - 5][C + 7] = '_';
    Spaceship[R - 5][C + 8] = '_';
    Spaceship[R - 5][C + 9] = '_';
    Spaceship[R - 5][C + 10] = 'l';
    Spaceship[R - 5][C + 11] = '\\';
    Spaceship[R - 5][C + 12] = '/';
    Spaceship[R - 5][C + 13] = '_';
    Spaceship[R - 5][C + 14] = '_';
    Spaceship[R - 5][C + 15] = '\\';
    Spaceship[R - 5][C + 16] = '_';
    Spaceship[R - 5][C + 17] = '_';
    Spaceship[R - 5][C + 18] = '_';
    Spaceship[R - 5][C + 19] = '_';
    Spaceship[R - 5][C + 20] = '_';
    Spaceship[R - 5][C + 21] = '/';
    Spaceship[R - 5][C + 22] = '_';
    Spaceship[R - 5][C + 23] = '_';
    Spaceship[R - 5][C + 24] = '\\';
    Spaceship[R - 5][C + 25] = '/';
    Spaceship[R - 5][C + 26] = 'l';
    Spaceship[R - 5][C + 27] = '_';
    Spaceship[R - 5][C + 28] = '_';
    Spaceship[R - 5][C + 29] = '_';
    Spaceship[R - 5][C + 30] = ',';
    Spaceship[R - 5][C + 31] = '"';
    Spaceship[R - 5][C + 36] = ')';

    Spaceship[R - 4][C + 1] = '\\';
    Spaceship[R - 4][C + 35] = '/';

    Spaceship[R - 3][C + 2] = '"';
    Spaceship[R - 3][C + 3] = '-';
    Spaceship[R - 3][C + 4] = '.';
    Spaceship[R - 3][C + 5] = '_';
    Spaceship[R - 3][C + 12] = 'o';
    Spaceship[R - 3][C + 14] = 'O';
    Spaceship[R - 3][C + 16] = 'o';
    Spaceship[R - 3][C + 18] = 'O';
    Spaceship[R - 3][C + 20] = 'o';
    Spaceship[R - 3][C + 22] = 'O';
    Spaceship[R - 3][C + 24] = 'o';
    Spaceship[R - 3][C + 31] = '_';
    Spaceship[R - 3][C + 32] = ',';
    Spaceship[R - 3][C + 33] = '-';
    Spaceship[R - 3][C + 34] = '"';

    Spaceship[R - 2][C + 6] = '`';
    Spaceship[R - 2][C + 7] = '-';
    Spaceship[R - 2][C + 8] = '-';
    Spaceship[R - 2][C + 9] = 'Y';
    Spaceship[R - 2][C + 10] = '-';
    Spaceship[R - 2][C + 11] = '-';
    Spaceship[R - 2][C + 12] = '.';
    Spaceship[R - 2][C + 13] = '_';
    Spaceship[R - 2][C + 14] = '_';
    Spaceship[R - 2][C + 15] = '_';
    Spaceship[R - 2][C + 16] = '_';
    Spaceship[R - 2][C + 17] = '_';
    Spaceship[R - 2][C + 18] = '_';
    Spaceship[R - 2][C + 19] = '_';
    Spaceship[R - 2][C + 20] = '_';
    Spaceship[R - 2][C + 21] = '_';
    Spaceship[R - 2][C + 22] = '_';
    Spaceship[R - 2][C + 23] = '_';
    Spaceship[R - 2][C + 24] = '.';
    Spaceship[R - 2][C + 25] = '-';
    Spaceship[R - 2][C + 26] = '-';
    Spaceship[R - 2][C + 27] = 'Y';
    Spaceship[R - 2][C + 28] = '-';
    Spaceship[R - 2][C + 29] = '-';
    Spaceship[R - 2][C + 30] = '\'';


}

void MoveSpaceship(int& RH, int& CH, int& RS, int& CS, int& heroInShip, int& isAttached, int& fCanShip, int& ctTimeShip)
{


    if (!heroInShip)
    {
        int dx = RH - RS;
        if (dx < 0)dx = -dx;
        int dy = CH - CS;
        if (dy < 0)dy = -dy;
        if (dx < 4 && dy < 8)
        {
            heroInShip = 1;
        }
    }
    if (heroInShip)
    {
        isAttached = 1;

        CS -= 6;
        CH = CS;
    }
    if (CS <= 500)
    {
        if (RS >= mapR - 6)
        {
            ctTimeShip++;
            isAttached = 0;
            RH = mapR - 3;
            CH = 505;
            heroInShip = 0;
            if (ctTimeShip >= 6) fCanShip = 1;

            return;
        }
        isAttached = 1;

        RS += 4;
        RH = RS;
    }


}

void DrawBoat(char boat[][mapC], int R, int C)
{
    boat[R - 11][C + 0] = '|';
    boat[R - 10][C + 0] = '~';
    boat[R - 10][C + 1] = '~';
    boat[R - 10][C + 2] = '~';
    boat[R - 10][C + 3] = '~';
    boat[R - 10][C + 9] = '~';
    boat[R - 10][C + 10] = '~';
    boat[R - 10][C + 11] = '~';
    boat[R - 10][C + 12] = '~';
    boat[R - 10][C + 19] = '-';
    boat[R - 10][C + 20] = '-';
    boat[R - 10][C + 21] = '-';
    boat[R - 10][C + 22] = '-';
    boat[R - 10][C + 23] = '-';
    boat[R - 10][C + 44] = '|';

    boat[R - 9][C + 5] = '~';
    boat[R - 9][C + 6] = '~';
    boat[R - 9][C + 7] = '~';
    boat[R - 9][C + 19] = ')';
    boat[R - 9][C + 20] = '_';
    boat[R - 9][C + 21] = '_';
    boat[R - 9][C + 22] = '_';
    boat[R - 9][C + 23] = '(';
    boat[R - 9][C + 42] = '-';
    boat[R - 9][C + 43] = '-';
    boat[R - 9][C + 44] = '-';
    boat[R - 9][C + 45] = '-';
    boat[R - 9][C + 46] = '-';

    boat[R - 8][C + 21] = '|';
    boat[R - 8][C + 42] = ')';
    boat[R - 8][C + 43] = '_';
    boat[R - 8][C + 44] = '_';
    boat[R - 8][C + 45] = '_';
    boat[R - 8][C + 46] = '(';

    boat[R - 7][C + 17] = '-';
    boat[R - 7][C + 18] = '-';
    boat[R - 7][C + 19] = '-';
    boat[R - 7][C + 20] = '-';
    boat[R - 7][C + 21] = '-';
    boat[R - 7][C + 22] = '-';
    boat[R - 7][C + 23] = '-';
    boat[R - 7][C + 24] = '-';
    boat[R - 7][C + 25] = '-';
    boat[R - 7][C + 44] = '|';

    boat[R - 6][C + 16] = '/';
    boat[R - 6][C + 26] = '\\';
    boat[R - 6][C + 41] = '-';
    boat[R - 6][C + 42] = '-';
    boat[R - 6][C + 43] = '-';
    boat[R - 6][C + 44] = '-';
    boat[R - 6][C + 45] = '-';
    boat[R - 6][C + 46] = '-';
    boat[R - 6][C + 47] = '-';

    boat[R - 5][C + 15] = '/';
    boat[R - 5][C + 16] = '_';
    boat[R - 5][C + 17] = '_';
    boat[R - 5][C + 18] = '_';
    boat[R - 5][C + 19] = '_';
    boat[R - 5][C + 20] = '_';
    boat[R - 5][C + 21] = '_';
    boat[R - 5][C + 22] = '_';
    boat[R - 5][C + 23] = '_';
    boat[R - 5][C + 24] = '_';
    boat[R - 5][C + 25] = '_';
    boat[R - 5][C + 26] = '_';
    boat[R - 5][C + 27] = '\\';
    boat[R - 5][C + 40] = '/';
    boat[R - 5][C + 48] = '\\';

    boat[R - 4][C + 21] = '|';
    boat[R - 4][C + 39] = '/';
    boat[R - 4][C + 40] = '_';
    boat[R - 4][C + 41] = '_';
    boat[R - 4][C + 42] = '_';
    boat[R - 4][C + 43] = '_';
    boat[R - 4][C + 44] = '_';
    boat[R - 4][C + 45] = '_';
    boat[R - 4][C + 46] = '_';
    boat[R - 4][C + 47] = '_';
    boat[R - 4][C + 48] = '_';
    boat[R - 4][C + 49] = '\\';

    boat[R - 3][C + 14] = '-';
    boat[R - 3][C + 15] = '-';
    boat[R - 3][C + 16] = '-';
    boat[R - 3][C + 17] = '-';
    boat[R - 3][C + 18] = '-';
    boat[R - 3][C + 19] = '-';
    boat[R - 3][C + 20] = '-';
    boat[R - 3][C + 21] = '-';
    boat[R - 3][C + 22] = '-';
    boat[R - 3][C + 23] = '-';
    boat[R - 3][C + 24] = '-';
    boat[R - 3][C + 25] = '-';
    boat[R - 3][C + 26] = '-';
    boat[R - 3][C + 27] = '-';
    boat[R - 3][C + 28] = '-';
    boat[R - 3][C + 44] = '|';

    boat[R - 2][C + 13] = '/';
    boat[R - 2][C + 29] = '\\';
    boat[R - 2][C + 38] = '-';
    boat[R - 2][C + 39] = '-';
    boat[R - 2][C + 40] = '-';
    boat[R - 2][C + 41] = '-';
    boat[R - 2][C + 42] = '-';
    boat[R - 2][C + 43] = '-';
    boat[R - 2][C + 44] = '-';
    boat[R - 2][C + 45] = '-';
    boat[R - 2][C + 46] = '-';
    boat[R - 2][C + 47] = '-';
    boat[R - 2][C + 48] = '-';
    boat[R - 2][C + 49] = '-';
    boat[R - 2][C + 50] = '-';

    boat[R - 1][C + 12] = '/';
    boat[R - 1][C + 30] = '\\';
    boat[R - 1][C + 37] = '/';
    boat[R - 1][C + 51] = '\\';

    boat[R - 0][C + 11] = '/';
    boat[R - 0][C + 12] = '_';
    boat[R - 0][C + 13] = '_';
    boat[R - 0][C + 14] = '_';
    boat[R - 0][C + 15] = '_';
    boat[R - 0][C + 16] = '_';
    boat[R - 0][C + 17] = '_';
    boat[R - 0][C + 18] = '_';
    boat[R - 0][C + 19] = '_';
    boat[R - 0][C + 20] = '_';
    boat[R - 0][C + 21] = '_';
    boat[R - 0][C + 22] = '_';
    boat[R - 0][C + 23] = '_';
    boat[R - 0][C + 24] = '_';
    boat[R - 0][C + 25] = '_';
    boat[R - 0][C + 26] = '_';
    boat[R - 0][C + 27] = '_';
    boat[R - 0][C + 28] = '_';
    boat[R - 0][C + 29] = '_';
    boat[R - 0][C + 30] = '_';
    boat[R - 0][C + 31] = '\\';
    boat[R - 0][C + 36] = '/';
    boat[R - 0][C + 37] = '_';
    boat[R - 0][C + 38] = '_';
    boat[R - 0][C + 39] = '_';
    boat[R - 0][C + 40] = '_';
    boat[R - 0][C + 41] = '_';
    boat[R - 0][C + 42] = '_';
    boat[R - 0][C + 43] = '_';
    boat[R - 0][C + 44] = '_';
    boat[R - 0][C + 45] = '_';
    boat[R - 0][C + 46] = '_';
    boat[R - 0][C + 47] = '_';
    boat[R - 0][C + 48] = '_';
    boat[R - 0][C + 49] = '_';
    boat[R - 0][C + 50] = '_';
    boat[R - 0][C + 51] = '_';
    boat[R - 0][C + 52] = '\\';

    boat[R + 1][C + 9] = '_';
    boat[R + 1][C + 10] = '_';
    boat[R + 1][C + 11] = '_';
    boat[R + 1][C + 12] = '_';
    boat[R + 1][C + 13] = '_';
    boat[R + 1][C + 14] = '_';
    boat[R + 1][C + 15] = '_';
    boat[R + 1][C + 16] = '_';
    boat[R + 1][C + 17] = '_';
    boat[R + 1][C + 18] = '_';
    boat[R + 1][C + 19] = '_';
    boat[R + 1][C + 20] = '_';
    boat[R + 1][C + 21] = '|';
    boat[R + 1][C + 22] = '_';
    boat[R + 1][C + 23] = '_';
    boat[R + 1][C + 24] = '_';
    boat[R + 1][C + 25] = '_';
    boat[R + 1][C + 26] = '_';
    boat[R + 1][C + 27] = '_';
    boat[R + 1][C + 28] = '_';
    boat[R + 1][C + 29] = '_';
    boat[R + 1][C + 30] = '_';
    boat[R + 1][C + 31] = '_';
    boat[R + 1][C + 32] = '_';
    boat[R + 1][C + 33] = '_';
    boat[R + 1][C + 34] = '_';
    boat[R + 1][C + 35] = '_';
    boat[R + 1][C + 36] = '_';
    boat[R + 1][C + 37] = '_';
    boat[R + 1][C + 38] = '_';
    boat[R + 1][C + 39] = '_';
    boat[R + 1][C + 40] = '_';
    boat[R + 1][C + 41] = '_';
    boat[R + 1][C + 42] = '_';
    boat[R + 1][C + 43] = '_';
    boat[R + 1][C + 44] = '|';
    boat[R + 1][C + 45] = '_';
    boat[R + 1][C + 46] = '_';
    boat[R + 1][C + 47] = '_';
    boat[R + 1][C + 48] = '_';
    boat[R + 1][C + 49] = '_';
    boat[R + 1][C + 50] = '_';
    boat[R + 1][C + 51] = '_';
    boat[R + 1][C + 52] = '_';
    boat[R + 1][C + 53] = '_';
    boat[R + 1][C + 54] = '_';

    boat[R + 2][C + 10] = '\\';
    boat[R + 2][C + 11] = '_';
    boat[R + 2][C + 52] = '_';
    boat[R + 2][C + 53] = '/';

    boat[R + 3][C + 12] = '\\';
    boat[R + 3][C + 13] = '_';
    boat[R + 3][C + 14] = '_';
    boat[R + 3][C + 15] = '_';
    boat[R + 3][C + 16] = '_';
    boat[R + 3][C + 17] = '_';
    boat[R + 3][C + 18] = '_';
    boat[R + 3][C + 19] = '_';
    boat[R + 3][C + 20] = '_';
    boat[R + 3][C + 21] = '_';
    boat[R + 3][C + 22] = '_';
    boat[R + 3][C + 23] = '_';
    boat[R + 3][C + 24] = '_';
    boat[R + 3][C + 25] = '_';
    boat[R + 3][C + 26] = '_';
    boat[R + 3][C + 27] = '_';
    boat[R + 3][C + 28] = '_';
    boat[R + 3][C + 29] = '_';
    boat[R + 3][C + 30] = '_';
    boat[R + 3][C + 31] = '_';
    boat[R + 3][C + 32] = '_';
    boat[R + 3][C + 33] = '_';
    boat[R + 3][C + 34] = '_';
    boat[R + 3][C + 35] = '_';
    boat[R + 3][C + 36] = '_';
    boat[R + 3][C + 37] = '_';
    boat[R + 3][C + 38] = '_';
    boat[R + 3][C + 39] = '_';
    boat[R + 3][C + 40] = '_';
    boat[R + 3][C + 41] = '_';
    boat[R + 3][C + 42] = '_';
    boat[R + 3][C + 43] = '_';
    boat[R + 3][C + 44] = '_';
    boat[R + 3][C + 45] = '_';
    boat[R + 3][C + 46] = '_';
    boat[R + 3][C + 47] = '_';
    boat[R + 3][C + 48] = '_';
    boat[R + 3][C + 49] = '_';
    boat[R + 3][C + 50] = '_';
    boat[R + 3][C + 51] = '/';

    boat[R + 4][C + 5] = '~';
    boat[R + 4][C + 6] = '~';
    boat[R + 4][C + 7] = '.';
    boat[R + 4][C + 8] = '.';
    boat[R + 4][C + 22] = '.';
    boat[R + 4][C + 23] = '.';
    boat[R + 4][C + 24] = '.';
    boat[R + 4][C + 25] = '~';
    boat[R + 4][C + 26] = '~';
    boat[R + 4][C + 27] = '~';
    boat[R + 4][C + 28] = '.';
    boat[R + 4][C + 40] = '.';
    boat[R + 4][C + 41] = '.';
    boat[R + 4][C + 42] = '.';
    boat[R + 4][C + 43] = '.';
    boat[R + 4][C + 44] = '~';
    boat[R + 4][C + 45] = '~';
    boat[R + 4][C + 46] = '~';
    boat[R + 4][C + 47] = '.';
    boat[R + 4][C + 48] = '.';
    boat[R + 4][C + 49] = '.';
    boat[R + 4][C + 55] = '.';
    boat[R + 4][C + 56] = '.';
    boat[R + 4][C + 57] = '~';
}
void drawtrap(char trap[][mapC], int R, int C)
{
    trap[R - 4][C + 4] = '/';   trap[R - 4][C + 5] = '\\';
    trap[R - 3][C + 3] = '/';   trap[R - 3][C + 6] = '\\';
    trap[R - 2][C + 2] = '/';   trap[R - 2][C + 7] = '\\';
    trap[R - 1][C + 1] = '/';   trap[R - 1][C + 8] = '\\';
    trap[R - 0][C + 9] = '\\';

    trap[R - 4][C + 14] = '/';  trap[R - 4][C + 15] = '\\';
    trap[R - 3][C + 13] = '/';  trap[R - 3][C + 16] = '\\';
    trap[R - 2][C + 12] = '/';  trap[R - 2][C + 17] = '\\';
    trap[R - 1][C + 11] = '/';  trap[R - 1][C + 18] = '\\';
    trap[R - 0][C + 10] = '/';  trap[R - 0][C + 19] = '\\';


    trap[R - 4][C + 24] = '/';  trap[R - 4][C + 25] = '\\';
    trap[R - 3][C + 23] = '/';  trap[R - 3][C + 26] = '\\';
    trap[R - 2][C + 22] = '/';  trap[R - 2][C + 27] = '\\';
    trap[R - 1][C + 21] = '/';  trap[R - 1][C + 28] = '\\';
    trap[R - 0][C + 20] = '/';  trap[R - 0][C + 29] = '\\';


    trap[R - 4][C + 34] = '/';  trap[R - 4][C + 35] = '\\';
    trap[R - 3][C + 33] = '/';  trap[R - 3][C + 36] = '\\';
    trap[R - 2][C + 32] = '/';  trap[R - 2][C + 37] = '\\';
    trap[R - 1][C + 31] = '/';  trap[R - 1][C + 38] = '\\';
    trap[R - 0][C + 30] = '/';  trap[R - 0][C + 39] = '\\';


    trap[R - 4][C + 44] = '/';  trap[R - 4][C + 45] = '\\';
    trap[R - 3][C + 43] = '/';  trap[R - 3][C + 46] = '\\';
    trap[R - 2][C + 42] = '/';  trap[R - 2][C + 47] = '\\';
    trap[R - 1][C + 41] = '/';  trap[R - 1][C + 48] = '\\';
    trap[R - 0][C + 40] = '/';  trap[R - 0][C + 49] = '\\';


    trap[R - 4][C + 54] = '/';
    trap[R - 3][C + 53] = '/';
    trap[R - 2][C + 52] = '/';
    trap[R - 1][C + 51] = '/';
    trap[R - 0][C + 50] = '/';
}

void draWwallTrap(char  X[][mapC], int rtrap, int ctrap)
{



    for (int i = 0; i < 17; i++) {

        X[rtrap][ctrap + i] = 219;

    }

}

void MoveWallTrap(int& rmtrap, int& cmtrap, int& dir, int leftdir, int rightdir)
{

    cmtrap += dir;

    if (cmtrap <= leftdir && dir < 0) {
        cmtrap = leftdir;
        dir = 2;
    }

    if (cmtrap >= rightdir && dir > 0) {
        cmtrap = rightdir;
        dir = -2;

    }


}

void returnLookToScreen(int& ctHeroTime, int& dir, int heroIsAttached)
{
    if (heroIsAttached)
    {
        ctHeroTime = 0;
        return;
    }
    ctHeroTime++;
    if (!heroIsAttached && ctHeroTime >= 10 && dir != 0)
    {
        dir = 0;
        ctHeroTime = 0;
    }

}
void DrawHero(char hero[][mapC], int R, int C, int dir)
{


    if (dir == 0)
    {
        hero[R - 10][C + 2] = '(';
        hero[R - 10][C + 3] = 'O';
        hero[R - 10][C + 4] = '_';
        hero[R - 10][C + 5] = '/';
        hero[R - 10][C + 7] = '_';
        hero[R - 10][C + 8] = '_';
        hero[R - 10][C + 10] = '\\';
        hero[R - 10][C + 11] = '_';
        hero[R - 10][C + 12] = 'O';
        hero[R - 10][C + 13] = ')';

        hero[R - 9][C + 2] = '/';
        hero[R - 9][C + 4] = '(';
        hero[R - 9][C + 5] = '6';
        hero[R - 9][C + 6] = ')';
        hero[R - 9][C + 7] = '_';
        hero[R - 9][C + 8] = '_';
        hero[R - 9][C + 9] = '(';
        hero[R - 9][C + 10] = '6';
        hero[R - 9][C + 11] = ')';
        hero[R - 9][C + 13] = '\\';

        hero[R - 8][C + 1] = '(';
        hero[R - 8][C + 2] = '_';
        hero[R - 8][C + 3] = '_';
        hero[R - 8][C + 4] = '.';
        hero[R - 8][C + 5] = '-';
        hero[R - 8][C + 6] = '-';
        hero[R - 8][C + 7] = '\\';
        hero[R - 8][C + 8] = '/';
        hero[R - 8][C + 9] = '-';
        hero[R - 8][C + 10] = '-';
        hero[R - 8][C + 11] = '.';
        hero[R - 8][C + 12] = '_';
        hero[R - 8][C + 13] = '_';
        hero[R - 8][C + 14] = ')';

        hero[R - 7][C + 4] = '(';
        hero[R - 7][C + 5] = '_';
        hero[R - 7][C + 6] = '_';
        hero[R - 7][C + 7] = '|';
        hero[R - 7][C + 8] = '|';
        hero[R - 7][C + 9] = '_';
        hero[R - 7][C + 10] = '_';
        hero[R - 7][C + 11] = ')';

        hero[R - 6][C + 6] = '\'';
        hero[R - 6][C + 7] = '-';
        hero[R - 6][C + 8] = '-';
        hero[R - 6][C + 9] = '`';

        hero[R - 5][C + 5] = '.';
        hero[R - 5][C + 6] = '_';
        hero[R - 5][C + 7] = '|';
        hero[R - 5][C + 8] = '|';
        hero[R - 5][C + 9] = '_';
        hero[R - 5][C + 10] = '.';

        hero[R - 4][C + 4] = '/';
        hero[R - 4][C + 6] = '.';
        hero[R - 4][C + 7] = '.';
        hero[R - 4][C + 8] = '.';
        hero[R - 4][C + 9] = '.';
        hero[R - 4][C + 11] = '\\';

        hero[R - 3][C + 3] = '|';
        hero[R - 3][C + 4] = '|';
        hero[R - 3][C + 6] = ':';
        hero[R - 3][C + 7] = '.';
        hero[R - 3][C + 8] = '.';
        hero[R - 3][C + 9] = ':';
        hero[R - 3][C + 11] = '|';
        hero[R - 3][C + 12] = '|';

        hero[R - 2][C + 3] = '(';
        hero[R - 2][C + 5] = '|';
        hero[R - 2][C + 7] = '|';
        hero[R - 2][C + 8] = '|';
        hero[R - 2][C + 10] = '|';
        hero[R - 2][C + 12] = ')';

        hero[R - 1][C + 1] = '_';
        hero[R - 1][C + 2] = '_';
        hero[R - 1][C + 3] = ',';
        hero[R - 1][C + 4] = '-';
        hero[R - 1][C + 5] = '\'';
        hero[R - 1][C + 7] = '|';
        hero[R - 1][C + 8] = '|';
        hero[R - 1][C + 10] = '`';
        hero[R - 1][C + 11] = '-';
        hero[R - 1][C + 12] = ',';
        hero[R - 1][C + 13] = '_';
        hero[R - 1][C + 14] = '_';

        hero[R - 0][C + 0] = '(';
        hero[R - 0][C + 1] = '_';
        hero[R - 0][C + 2] = '_';
        hero[R - 0][C + 3] = '_';
        hero[R - 0][C + 4] = ',';
        hero[R - 0][C + 5] = '-';
        hero[R - 0][C + 6] = '-';
        hero[R - 0][C + 7] = '\'';
        hero[R - 0][C + 8] = '\'';
        hero[R - 0][C + 9] = '-';
        hero[R - 0][C + 10] = '-';
        hero[R - 0][C + 11] = ',';
        hero[R - 0][C + 12] = '_';
        hero[R - 0][C + 13] = '_';
        hero[R - 0][C + 14] = '_';
        hero[R - 0][C + 15] = ')';
    }
    if (dir == 1)
    {
        hero[R - 10][C + 0] = '_';
        hero[R - 10][C + 1] = '_';
        hero[R - 10][C + 2] = '_';
        hero[R - 10][C + 3] = '(';
        hero[R - 10][C + 4] = 'O';
        hero[R - 10][C + 5] = '_';
        hero[R - 10][C + 7] = '\\';

        hero[R - 9][C + 0] = '\'';
        hero[R - 9][C + 3] = '/';
        hero[R - 9][C + 6] = '(';
        hero[R - 9][C + 7] = '6';
        hero[R - 9][C + 8] = ')';

        hero[R - 8][C + 0] = '\'';
        hero[R - 8][C + 3] = '(';
        hero[R - 8][C + 4] = '_';
        hero[R - 8][C + 5] = '_';
        hero[R - 8][C + 6] = '.';
        hero[R - 8][C + 7] = '-';
        hero[R - 8][C + 8] = '-';
        hero[R - 8][C + 9] = '\\';

        hero[R - 7][C + 0] = '\'';
        hero[R - 7][C + 5] = '(';
        hero[R - 7][C + 6] = '_';
        hero[R - 7][C + 7] = '_';
        hero[R - 7][C + 8] = '|';

        hero[R - 6][C + 1] = '`';
        hero[R - 6][C + 2] = '-';
        hero[R - 6][C + 3] = '-';
        hero[R - 6][C + 4] = '-';
        hero[R - 6][C + 5] = '\'';

        hero[R - 5][C + 1] = '_';
        hero[R - 5][C + 2] = '|';
        hero[R - 5][C + 3] = '|';
        hero[R - 5][C + 4] = '_';
        hero[R - 5][C + 6] = '_';
        hero[R - 5][C + 7] = '_';
        hero[R - 5][C + 8] = '_';
        hero[R - 5][C + 9] = '_';

        hero[R - 4][C + 1] = '`';
        hero[R - 4][C + 2] = '\\';
        hero[R - 4][C + 3] = '\\';
        hero[R - 4][C + 5] = '`';
        hero[R - 4][C + 6] = '-';
        hero[R - 4][C + 7] = '-';
        hero[R - 4][C + 8] = '-';
        hero[R - 4][C + 9] = '-';
        hero[R - 4][C + 10] = '(';
        hero[R - 4][C + 11] = ')';

        hero[R - 3][C + 1] = '.';
        hero[R - 3][C + 2] = '.';
        hero[R - 3][C + 3] = '\\';
        hero[R - 3][C + 4] = '\\';
        hero[R - 3][C + 5] = '`';

        hero[R - 2][C + 2] = '`';
        hero[R - 2][C + 3] = '(';
        hero[R - 2][C + 4] = ')';

        hero[R - 1][C + 1] = '|';
        hero[R - 1][C + 3] = '|';
        hero[R - 1][C + 4] = '`';
        hero[R - 1][C + 5] = '-';
        hero[R - 1][C + 6] = ',';
        hero[R - 1][C + 7] = '_';
        hero[R - 1][C + 8] = '_';
        hero[R - 1][C + 9] = '_';
        hero[R - 1][C + 10] = '_';
        hero[R - 1][C + 11] = '_';
        hero[R - 1][C + 12] = '_';

        hero[R - 0][C + 1] = '`';
        hero[R - 0][C + 2] = '_';
        hero[R - 0][C + 3] = '`';
        hero[R - 0][C + 4] = '_';
        hero[R - 0][C + 5] = '_';
        hero[R - 0][C + 6] = '_';
        hero[R - 0][C + 7] = ',';
        hero[R - 0][C + 8] = '_';
        hero[R - 0][C + 9] = '_';
        hero[R - 0][C + 10] = '_';
        hero[R - 0][C + 11] = ')';
        hero[R - 0][C + 12] = '_';
        hero[R - 0][C + 13] = ')';
    }
    if (dir == -1)
    {
        hero[R - 10][C + 6] = '/';
        hero[R - 10][C + 8] = '_';
        hero[R - 10][C + 9] = 'O';
        hero[R - 10][C + 10] = ')';
        hero[R - 10][C + 11] = '_';
        hero[R - 10][C + 12] = '_';
        hero[R - 10][C + 13] = '_';

        hero[R - 9][C + 5] = '(';
        hero[R - 9][C + 6] = '6';
        hero[R - 9][C + 7] = ')';
        hero[R - 9][C + 10] = '\\';
        hero[R - 9][C + 13] = '\'';

        hero[R - 8][C + 4] = '/';
        hero[R - 8][C + 5] = '-';
        hero[R - 8][C + 6] = '-';
        hero[R - 8][C + 7] = '.';
        hero[R - 8][C + 8] = '_';
        hero[R - 8][C + 9] = '_';
        hero[R - 8][C + 10] = ')';
        hero[R - 8][C + 13] = '\'';

        hero[R - 7][C + 5] = '|';
        hero[R - 7][C + 6] = '_';
        hero[R - 7][C + 7] = '_';
        hero[R - 7][C + 8] = ')';
        hero[R - 7][C + 13] = '\'';

        hero[R - 6][C + 7] = '\'';
        hero[R - 6][C + 8] = '_';
        hero[R - 6][C + 9] = '_';
        hero[R - 6][C + 10] = '_';
        hero[R - 6][C + 11] = '_';
        hero[R - 6][C + 12] = '\'';

        hero[R - 5][C + 3] = '_';
        hero[R - 5][C + 4] = '_';
        hero[R - 5][C + 5] = '_';
        hero[R - 5][C + 6] = '_';
        hero[R - 5][C + 8] = '_';
        hero[R - 5][C + 9] = '|';
        hero[R - 5][C + 10] = '|';
        hero[R - 5][C + 11] = '_';

        hero[R - 4][C + 1] = '(';
        hero[R - 4][C + 2] = ')';
        hero[R - 4][C + 3] = '-';
        hero[R - 4][C + 4] = '-';
        hero[R - 4][C + 5] = '-';
        hero[R - 4][C + 6] = '-';
        hero[R - 4][C + 7] = '\'';
        hero[R - 4][C + 9] = '/';
        hero[R - 4][C + 10] = '/';
        hero[R - 4][C + 11] = '\'';

        hero[R - 3][C + 7] = '\'';
        hero[R - 3][C + 8] = '/';
        hero[R - 3][C + 9] = '/';
        hero[R - 3][C + 10] = '.';
        hero[R - 3][C + 11] = '.';

        hero[R - 2][C + 7] = '(';
        hero[R - 2][C + 9] = ')';
        hero[R - 2][C + 10] = '\'';

        hero[R - 1][C + 1] = '_';
        hero[R - 1][C + 2] = '_';
        hero[R - 1][C + 3] = '_';
        hero[R - 1][C + 4] = '_';
        hero[R - 1][C + 5] = ',';
        hero[R - 1][C + 6] = '-';
        hero[R - 1][C + 7] = '\'';
        hero[R - 1][C + 9] = '|';
        hero[R - 1][C + 11] = '|';

        hero[R - 0][C + 0] = '(';
        hero[R - 0][C + 1] = '_';
        hero[R - 0][C + 2] = '(';
        hero[R - 0][C + 3] = '_';
        hero[R - 0][C + 4] = '_';
        hero[R - 0][C + 5] = '_';
        hero[R - 0][C + 6] = ',';
        hero[R - 0][C + 7] = '_';
        hero[R - 0][C + 8] = '_';
        hero[R - 0][C + 9] = '\'';
        hero[R - 0][C + 10] = '_';
        hero[R - 0][C + 11] = '\'';
    }
    if (dir == 2)
    {
        hero[R - 10][C + 5] = '_';
        hero[R - 10][C + 6] = '_';
        hero[R - 10][C + 7] = '_';
        hero[R - 10][C + 8] = '(';
        hero[R - 10][C + 9] = 'O';
        hero[R - 10][C + 10] = '_';
        hero[R - 10][C + 12] = '\\';

        hero[R - 9][C + 5] = '\'';
        hero[R - 9][C + 8] = '/';
        hero[R - 9][C + 11] = '(';
        hero[R - 9][C + 12] = '6';
        hero[R - 9][C + 13] = ')';

        hero[R - 8][C + 5] = '\'';
        hero[R - 8][C + 8] = '(';
        hero[R - 8][C + 9] = '_';
        hero[R - 8][C + 10] = '_';
        hero[R - 8][C + 11] = '.';
        hero[R - 8][C + 12] = '-';
        hero[R - 8][C + 13] = '-';
        hero[R - 8][C + 14] = '\\';

        hero[R - 7][C + 5] = '\'';
        hero[R - 7][C + 10] = '(';
        hero[R - 7][C + 11] = '_';
        hero[R - 7][C + 12] = '_';
        hero[R - 7][C + 13] = '|';

        hero[R - 6][C + 6] = '`';
        hero[R - 6][C + 7] = '-';
        hero[R - 6][C + 8] = '-';
        hero[R - 6][C + 9] = '-';
        hero[R - 6][C + 10] = '\'';

        hero[R - 5][C + 3] = '_';
        hero[R - 5][C + 4] = '_';
        hero[R - 5][C + 5] = '_';
        hero[R - 5][C + 6] = '_';
        hero[R - 5][C + 7] = '|';
        hero[R - 5][C + 8] = '|';
        hero[R - 5][C + 9] = '_';
        hero[R - 5][C + 10] = '_';
        hero[R - 5][C + 11] = '_';
        hero[R - 5][C + 12] = '_';
        hero[R - 5][C + 13] = '_';

        hero[R - 4][C + 0] = '(';
        hero[R - 4][C + 2] = ')';
        hero[R - 4][C + 3] = '-';
        hero[R - 4][C + 4] = '-';
        hero[R - 4][C + 5] = '-';
        hero[R - 4][C + 6] = '-';
        hero[R - 4][C + 8] = '*';
        hero[R - 4][C + 9] = '*';
        hero[R - 4][C + 11] = '_';
        hero[R - 4][C + 12] = '_';
        hero[R - 4][C + 13] = '_';
        hero[R - 4][C + 14] = '(';
        hero[R - 4][C + 16] = ')';

        hero[R - 3][C + 6] = '|';
        hero[R - 3][C + 7] = '.';
        hero[R - 3][C + 8] = '.';
        hero[R - 3][C + 9] = '.';
        hero[R - 3][C + 11] = '\'';
        hero[R - 3][C + 12] = '|';

        hero[R - 2][C + 6] = '/';
        hero[R - 2][C + 8] = '/';
        hero[R - 2][C + 9] = '_';
        hero[R - 2][C + 10] = '|';
        hero[R - 2][C + 12] = '|';

        hero[R - 1][C + 5] = '/';
        hero[R - 1][C + 6] = '_';
        hero[R - 1][C + 7] = '_';
        hero[R - 1][C + 8] = '_';
        hero[R - 1][C + 9] = '_';
        hero[R - 1][C + 10] = ')';
        hero[R - 1][C + 12] = '|';
        hero[R - 1][C + 13] = '_';
        hero[R - 1][C + 14] = '_';

        hero[R - 0][C + 10] = '|';
        hero[R - 0][C + 11] = '_';
        hero[R - 0][C + 12] = '_';
        hero[R - 0][C + 13] = '_';
        hero[R - 0][C + 14] = '_';
        hero[R - 0][C + 15] = ')';
    }
    if (dir == -2)
    {
        hero[R - 10][C + 2] = '(';
        hero[R - 10][C + 3] = 'o';
        hero[R - 10][C + 4] = '_';
        hero[R - 10][C + 5] = '/';
        hero[R - 10][C + 7] = '_';
        hero[R - 10][C + 8] = '_';
        hero[R - 10][C + 10] = '\\';
        hero[R - 10][C + 11] = '_';
        hero[R - 10][C + 12] = 'o';
        hero[R - 10][C + 13] = ')';

        hero[R - 9][C + 2] = '/';
        hero[R - 9][C + 4] = '(';
        hero[R - 9][C + 5] = '6';
        hero[R - 9][C + 6] = ')';
        hero[R - 9][C + 7] = '_';
        hero[R - 9][C + 8] = '_';
        hero[R - 9][C + 9] = '(';
        hero[R - 9][C + 10] = '6';
        hero[R - 9][C + 11] = ')';
        hero[R - 9][C + 13] = '\\';

        hero[R - 8][C + 1] = '(';
        hero[R - 8][C + 2] = '_';
        hero[R - 8][C + 3] = '_';
        hero[R - 8][C + 4] = '.';
        hero[R - 8][C + 5] = '-';
        hero[R - 8][C + 6] = '-';
        hero[R - 8][C + 7] = '\\';
        hero[R - 8][C + 8] = '/';
        hero[R - 8][C + 9] = '-';
        hero[R - 8][C + 10] = '-';
        hero[R - 8][C + 11] = '.';
        hero[R - 8][C + 12] = '_';
        hero[R - 8][C + 13] = '_';
        hero[R - 8][C + 14] = ')';

        hero[R - 7][C + 4] = '(';
        hero[R - 7][C + 5] = '_';
        hero[R - 7][C + 6] = '_';
        hero[R - 7][C + 7] = '|';
        hero[R - 7][C + 8] = '|';
        hero[R - 7][C + 9] = '_';
        hero[R - 7][C + 10] = '_';
        hero[R - 7][C + 11] = ')';

        hero[R - 6][C + 6] = '\'';
        hero[R - 6][C + 7] = '-';
        hero[R - 6][C + 8] = '-';
        hero[R - 6][C + 9] = '`';

        hero[R - 5][C + 2] = '_';
        hero[R - 5][C + 3] = '_';
        hero[R - 5][C + 4] = '_';
        hero[R - 5][C + 5] = '_';
        hero[R - 5][C + 6] = '_';
        hero[R - 5][C + 7] = '|';
        hero[R - 5][C + 8] = '|';
        hero[R - 5][C + 9] = '_';
        hero[R - 5][C + 10] = '_';
        hero[R - 5][C + 11] = '_';
        hero[R - 5][C + 12] = '_';
        hero[R - 5][C + 13] = '_';

        hero[R - 4][C + 0] = '(';
        hero[R - 4][C + 1] = ')';
        hero[R - 4][C + 2] = '-';
        hero[R - 4][C + 3] = '-';
        hero[R - 4][C + 4] = '-';
        hero[R - 4][C + 5] = '-';
        hero[R - 4][C + 6] = '.';
        hero[R - 4][C + 7] = '.';
        hero[R - 4][C + 8] = '.';
        hero[R - 4][C + 9] = '.';
        hero[R - 4][C + 10] = '-';
        hero[R - 4][C + 11] = '-';
        hero[R - 4][C + 12] = '-';
        hero[R - 4][C + 13] = '-';
        hero[R - 4][C + 14] = '(';
        hero[R - 4][C + 15] = ')';

        hero[R - 3][C + 3] = '|';
        hero[R - 3][C + 4] = '|';
        hero[R - 3][C + 6] = ':';
        hero[R - 3][C + 7] = '.';
        hero[R - 3][C + 8] = '.';
        hero[R - 3][C + 9] = ':';
        hero[R - 3][C + 11] = '|';
        hero[R - 3][C + 12] = '|';

        hero[R - 2][C + 3] = '(';
        hero[R - 2][C + 5] = '|';
        hero[R - 2][C + 7] = '|';
        hero[R - 2][C + 8] = '|';
        hero[R - 2][C + 10] = '|';
        hero[R - 2][C + 12] = ')';

        hero[R - 1][C + 1] = '_';
        hero[R - 1][C + 2] = '_';
        hero[R - 1][C + 3] = ',';
        hero[R - 1][C + 4] = '-';
        hero[R - 1][C + 5] = '\'';
        hero[R - 1][C + 7] = '|';
        hero[R - 1][C + 8] = '|';
        hero[R - 1][C + 10] = '`';
        hero[R - 1][C + 11] = '-';
        hero[R - 1][C + 12] = ',';
        hero[R - 1][C + 13] = '_';
        hero[R - 1][C + 14] = '_';

        hero[R - 0][C + 0] = '(';
        hero[R - 0][C + 1] = '_';
        hero[R - 0][C + 2] = '_';
        hero[R - 0][C + 3] = '_';
        hero[R - 0][C + 4] = ',';
        hero[R - 0][C + 5] = '-';
        hero[R - 0][C + 6] = '-';
        hero[R - 0][C + 7] = '\'';
        hero[R - 0][C + 8] = '\'';
        hero[R - 0][C + 9] = '-';
        hero[R - 0][C + 10] = '-';
        hero[R - 0][C + 11] = ',';
        hero[R - 0][C + 12] = '_';
        hero[R - 0][C + 13] = '_';
        hero[R - 0][C + 14] = '_';
        hero[R - 0][C + 15] = ')';
    }


}



void upmoveheroladder(int& RH, int& CH, int rladder, int cladder, int& dir, int& isAttached)
{

    int cladd2 = cladder + 12;
    int rladd = rladder + 22;
    if (RH > rladder && RH <= rladd && CH >= cladder && CH <= cladd2)
    {
        dir = -2;
        RH -= 3;
        isAttached = 1;

    }


}
void dwmoveheroladder(int& RH, int& CH, int rladder, int cladder, int& dir, int& isAttached)
{

    int cladd2 = cladder + 12;
    int rladd = rladder + 22;
    if (RH >= rladder && RH <= rladd && CH >= cladder && CH <= cladd2)
    {
        dir = -2;
        RH += 3;
        isAttached = 1;

    }


}


void DrawLadder(char X[][mapC], int rladder, int cladder) {
    for (int i = 0; i < 20; i++) {
        for (int b = 0; b < 16; b++) {

            X[rladder + i][cladder] = 204;

            if (i % 3 == 0) {
                X[rladder + i][cladder + b] = 205;
            }
            X[rladder + i][cladder + 16] = 185;

        }
    }

    for (int i = 0; i < 22; i++) {

        X[rladder + i][cladder] = 186;


    }


    for (int i = 0; i < 22; i++) {
        X[rladder + i][cladder + 16] = 186;


    }

}
void moveElevator(int& rElev, int& dirELev, int& elevPause)
{
    const int HERO_ON_ELEV_OFF = 10;


    const int TOP_R = (mapR - 66) - HERO_ON_ELEV_OFF;
    const int BOTTOM_R = (mapR - 38) - HERO_ON_ELEV_OFF;

    const int STOP_FRAMES = 18;

    if (elevPause > 0) { elevPause--; return; }

    rElev += dirELev;


    if (rElev <= TOP_R)
    {
        rElev = TOP_R;
        dirELev = 1;
        elevPause = STOP_FRAMES;
    }


    if (rElev >= BOTTOM_R)
    {
        rElev = BOTTOM_R;
        dirELev = -1;
        elevPause = STOP_FRAMES;
    }
}

void moveinstelvetr(int& RH, int& CH, int rElev, int cElev, int& heroOnElevator, int& dirH)
{
    int heroTop = RH - 10;
    int heroBottom = RH;
    int heroLeft = CH;
    int heroRight = CH + 14;

    int elevTop = rElev;
    int elevBottom = rElev + 11;
    int elevLeft = cElev;
    int elevRight = cElev + 17;

    bool overlap =
        !(heroRight < elevLeft || heroLeft > elevRight ||
            heroBottom < elevTop || heroTop > elevBottom);

    if (overlap)
    {
        heroOnElevator = 1;
        RH = rElev + 10;
        CH = cElev + 2;
        dirH = 0;
    }
    else
    {
        heroOnElevator = 0;
    }
}

void drawElevator(char X[][mapC], int rElev, int cElev)

{
    int posr;
    int posc;
    for (int i = 1; i < 12; i++) {
        X[rElev + i][cElev] = 186;
        posr = rElev + i;

    }
    X[rElev][cElev] = 186;
    for (int i = 0; i < 18; i++) {

        X[rElev][cElev + i] = 205;
        posc = cElev + i;
    }

    for (int i = 1; i < 12; i++) {
        X[rElev + i][posc] = 186;

    }
    for (int i = 1; i < 12; i++) {
        X[rElev + i][cElev + 4] = 186;
    }
    for (int i = 1; i < 12; i++) {
        X[rElev + i][cElev + 8] = 186;
    }

    for (int i = 1; i < 12; i++) {
        X[rElev + i][cElev + 12] = 186;
    }

    for (int i = 0; i < 18; i++) {
        X[posr][cElev + i] = 205;
    }

}
/*
void isHeroNearTrap(char X[][mapC], int RH, int CH, int& ctPowerHero)
{
    int rStart = RH - HERO_H;
    if (rStart < 0)
    {
        rStart = 0;
    }

    int rEnd = RH + 1;
    if (rEnd >= mapR)
    {
        rEnd = mapR - 1;
    }


    int cStart = CH;
    if (cStart < 0)
    {
        cStart = 0;
    }


    int cEnd = CH + HERO_W - 1;
    if (cEnd >= mapC)
    {
        cEnd = mapC - 1;
    }


    for (int r = rStart; r <= rEnd; r++)
    {
        for (int c = cStart; c <= cEnd; c++)
        {
            if (X[r][c] == '/' || X[r][c] == '\\')
            {
                ctPowerHero = 0;
                return;
            }
        }
    }
}
*/
int isWall(char C)
{
    return (C == (char)194 || C == (char)193 || C == (char)197 ||
        C == (char)196 || C == (char)219 ||
        C == (char)179 || C == (char)217 || C == (char)191 ||
        C == (char)218 || C == (char)192);

}
int isLadder(char C)
{
    return C == (char)205 || C == (char)186 || C == (char)185 || C == (char)204;
}

void moveherointrap(char X[][mapC], int& RH, int& CH, int rmtrap, int cmtrap, int dirTrap)
{

    if (RH + 1 != rmtrap)
    {
        return;
    }

    int heroLeft = CH;
    int heroRight = CH + HERO_W - 1;

    int platLeft = cmtrap;
    int platRight = cmtrap + 16;


    if (heroRight < platLeft || heroLeft > platRight)
    {
        return;
    }


    int steps = dirTrap;
    int sgn;

    if (steps > 0)
    {
        sgn = 1;
    }

    else
    {
        sgn = -1;
    }

    if (steps < 0)
    {
        steps = -steps;
    }

    for (int i = 0; i < steps; i++)
    {
        if (sgn > 0)
        {
            int cTest = CH + HERO_W + 1;
            int ok = 1;

            for (int r = RH - HERO_H; r <= RH; r++)
            {
                if (isWall(X[r][cTest]))
                {
                    ok = 0;
                    break;
                }
            }

            if (ok == 0)
            {
                break;
            }

            CH++;
        }
        else
        {
            int cTest = CH - 1;
            int ok = 1;

            for (int r = RH - HERO_H; r <= RH; r++)
            {
                if (isWall(X[r][cTest]))
                {
                    ok = 0;
                    break;
                }
            }

            if (ok == 0)
            {
                break;
            }

            CH--;
        }
    }
}

bool heroOverLapsLadder(char X[][mapC], int RH, int CH)
{
    int midC = CH + (HERO_W / 2);
    for (int r = RH - HERO_H; r <= RH; r++)
    {
        if (isLadder(X[r][midC])) return true;
    }
    return false;
}
bool CanMoveRight(char X[][mapC], int RH, int CH)
{
    int c = CH + HERO_W + 1;
    for (int r = RH - HERO_H; r <= RH; r++)
    {
        if (isWall(X[r][c])) return false;
    }
    return true;
}


bool CanMoveLeft(char X[][mapC], int RH, int CH)
{
    int c = CH - 1;
    for (int r = RH - HERO_H; r <= RH; r++)
    {
        if (isWall(X[r][c])) return false;
    }
    return true;
}

bool CanMoveUp(char X[][mapC], int RH, int CH)
{
    int r = RH - HERO_H - 1;
    for (int c = CH; c <= CH + HERO_W - 1; c++)
    {
        if (isWall(X[r][c])) return false;
    }
    return true;
}


bool CanMoveDown(char X[][mapC], int RH, int CH)
{
    int r = RH + 1;
    for (int c = CH; c <= CH + HERO_W - 1; c++)
    {
        if (isWall(X[r][c])) return false;

    }
    return true;
}

void MoveHero(int& RH, int& CH, char ch, int& dir, char X[][mapC], int& ctJumpHero, int& jumpPowerT, int& jumpPowerL, int& isAttached, int rladder, int cladder,
    int br[], int bc[], char bulletDir[])
{
    int SPEED = 4;
    bool onLadder = heroOverLapsLadder(X, RH, CH);
    if (!isAttached && IsHeroOnStuckWeb(RH, CH)) SPEED = 2;

    if (ch == 0)
    {
        dir = 0;
    }
    if (!isAttached && onLadder && (ch == 'w' || ch == 's'))
    {
        isAttached = 1;
        dir = -2;
        jumpPowerT = 0;
        jumpPowerL = 0;
        ctJumpHero = 0;
    }

    if (isAttached)
    {
        if (ch == 'a' || ch == 'd' || ch == 32)
        {
            isAttached = 0;
        }

        if (!heroOverLapsLadder(X, RH, CH))
            isAttached = 0;

    }
    if (ch == 'd' && !isAttached)
    {
        dir = 1;
        for (int i = 0; i < SPEED; i++)
        {
            if (CanMoveRight(X, RH, CH)) CH++;
            else break;
        }
    }

    if (ch == 'a' && !isAttached)
    {
        dir = -1;
        for (int i = 0; i < SPEED; i++)
        {
            if (CanMoveLeft(X, RH, CH)) CH--;
            else break;
        }
    }


    if (ch == 'w')
    {

        upmoveheroladder(RH, CH, rladder, cladder, dir, isAttached);
        if (CH >= 740)
        {

            for (int i = 0;i < SPEED;i++)
            {
                if (CanMoveUp(X, RH, CH))
                {
                    RH--;
                }
                else
                {
                    break;
                }

            }
        }
    }

    if (ch == 's')
    {
        dwmoveheroladder(RH, CH, rladder, cladder, dir, isAttached);
        if (CH >= 740)
        {



            for (int i = 0;i < SPEED;i++)
            {
                if (CanMoveDown(X, RH, CH))
                {
                    RH++;
                }
                else
                {
                    break;
                }
            }
        }
    }






    if (ch == 'f')
    {
        for (int i = 0; i < 20; i++)
        {
            if (br[i] == -1)
            {
                if (dir == 1)
                {
                    bulletDir[i] = 'R';
                    br[i] = RH - 4;
                    bc[i] = CH + 13;
                }
                else if (dir == -1)
                {
                    bulletDir[i] = 'L';
                    br[i] = RH - 4;
                    bc[i] = CH - 0;
                }
                else if (dir == 0)
                {
                    bulletDir[i] = 'U';
                    br[i] = RH - 20;
                    bc[i] = CH + 8;
                }
                break;
            }
        }
    }


    if (ch == 32 && isAttached == 0)
    {
        if (ctJumpHero < 2)
        {
            jumpPowerT = 5;
            jumpPowerL = 3;
            ctJumpHero++;
        }
    }

}




void checkPlaceHero(char X[][mapC], int& RH, int& CH, int& ctJumpHero, int& jumpPower, int& jumpPowerL, int& dir, int& isAttached)
{
    if (isAttached)
    {
        jumpPower = 0;
        jumpPowerL = 0;
        ctJumpHero = 0;
        return;
    }
    bool inAir = (jumpPower > 0) || CanMoveDown(X, RH, CH);

    if (jumpPower > 0)
    {
        if (CanMoveUp(X, RH, CH))
        {
            RH--;
            jumpPower--;


        }
        else
        {
            jumpPower = 0;
        }
    }
    else
    {
        if (CanMoveDown(X, RH, CH))
        {
            RH++;
        }
        else
        {
            ctJumpHero = 0;
            jumpPower = 0;
            jumpPowerL = 0;
        }
    }


    if (jumpPowerL > 0 && inAir)
    {

        if (dir == 1 && CanMoveRight(X, RH, CH))
        {
            CH++;
            jumpPowerL--;
        }
        else if (dir == -1 && CanMoveLeft(X, RH, CH))
        {
            CH--;
            jumpPowerL--;
        }
        else
        {
            jumpPowerL = 0;
        }
    }

}


int HitEnemy(int PR, int PC, Enmey& E)
{

    int top = E.RE - E.hitTop;
    int bottom = E.RE;
    int left = E.CE;
    int right = E.CE + E.hitRight;

    if (PR >= top && PR <= bottom && PC >= left && PC <= right)
    {
        return 1;

    }
    return 0;
}
int moveBulletmulitble(char X[][mapC], int& br, int& bc, char bulletDir, Enmey E[], int N)
{

    if (br == -1)
    {
        return 0;

    }
    int newr = br;
    int newc = bc;


    if (bulletDir == 'R')
    {
        newc += 3;
    }

    else if (bulletDir == 'L')
    {
        newc -= 3;

    }

    else if (bulletDir == 'U')
    {

        newr -= 3;

    }


    if (newc < 0 || newc > mapC - 2 || newr < 0 || newr > mapR - 2)
    {
        br = -1;
        bc = -1;
        return 0;
    }
    if (E[N].healthy > 0 && HitEnemy(newr, newc, E[N]))
    {
        E[N].healthy -= 2;
        if (E[N].healthy < 0) E[N].healthy = 0;
        br = -1;
        bc = -1;
        return 0;
    }

    if (X[newr][newc] != ' ')
    {
        br = -1;
        bc = -1;
        return 0;
    }


    X[br][bc] = ' ';

    br = newr;
    bc = newc;

    X[br][bc] = 249;

    return 1;
}




void draw_lazer(char x[][mapC], int RH, int CH, int dir, int& posR, int& posC)
{
    posR = RH - 5;

    if (dir == 1)
    {
        posC = CH + 13;
    }
    else if (dir == -1)
    {
        posC = CH;
    }

    x[posR][posC] = 220;
}

int maxLazerLen = 200;
void lazer(char x[][mapC], int& posR, int& posC, int& fl, int& lazerLen, int dir, Enmey E[], int N)
{
    if (fl == 0)
    {
        return;

    }

    int r, c;

    for (int i = 0; i < lazerLen; i++)
    {
        if (dir == 1)
        {
            r = posR - i;
            c = posC + i;
        }
        else
        {
            r = posR;
            c = posC - i;
        }

        if (r >= 0 && r < mapR && c >= 0 && c < mapC)
        {
            x[r][c] = ' ';

        }
        if (E[N].healthy > 0 && HitEnemy(r, c, E[N]))
        {
            E[N].healthy -= 2;

            fl = 0;
            lazerLen = 0;;
            return;
        }
    }


    if (lazerLen < maxLazerLen)
    {
        lazerLen += 5;

    }

    for (int i = 0; i < lazerLen; i++)
    {
        if (dir == 1)
        {
            r = posR - i;
            c = posC + i;
        }
        else
        {
            r = posR;
            c = posC - i;
        }


        if (r < 0 || r >= mapR || c < 0 || c >= mapC)
        {
            fl = 0;
            lazerLen = 0;
            return;
        }

        char lazermap = x[r][c];

        if (lazermap != ' ' && lazermap != 176 && lazermap != 177 && lazermap != 178)
        {
            fl = 0;
            lazerLen = 0;
            return;
        }
    }

    for (int i = 0; i < lazerLen; i++)
    {
        if (dir == 1)
        {
            r = posR - i;
            c = posC + i;
        }
        else
        {
            r = posR;
            c = posC - i;
        }

        if (r >= 0 && r < mapR && c >= 0 && c < mapC)
        {
            x[r][c] = 220;

        }
        if (E[N].healthy > 0 && HitEnemy(r, c, E[N]))
        {
            E[N].healthy -= 2;

            fl = 0;
            lazerLen = 0;;
            return;
        }
    }
}

struct EnemyBullet
{
    int r, c;
    int active;
    char dir;
    int timeBul;
    EnemyBullet()
    {
        r = -1; c = -1; active = 0; dir = 'R'; timeBul = 0;
    }
};

int PointInHero(int pr, int pc, int RH, int CH)
{

    int top = RH - HERO_H;
    int bottom = RH;

    int left = CH;
    int right = CH + HERO_W + 3;

    return (pr >= top && pr <= bottom && pc >= left && pc <= right);
}

void KnockBackHero(char X[][mapC], int& RH, int& CH, int pushDir, int steps, int& ctPowerHero)
{
    int hit = 0;
    for (int i = 0; i < steps; i++)
    {
        if (pushDir == 1)
        {
            if (CanMoveRight(X, RH, CH))
            {
                CH += 1;
                hit = 1;

            }
            else
            {
                break;
            }
        }
        else
        {
            if (CanMoveLeft(X, RH, CH))
            {
                CH--;
                hit = 1;
            }
            else
            {
                break;
            }
        }
    }
    if (hit)
    {
        ctPowerHero--;
    }
}

int UpdateElephantBullet(char X[][mapC], EnemyBullet& B, int& RH, int& CH, int knockSteps, int& ctPowerHero)
{
    char BULLET_CHAR = (char)249;


    if (!B.active || B.r == -1 || B.c == -1)
    {
        return 0;
    }



    if (B.r >= 0 && B.r < mapR && B.c >= 0 && B.c < mapC)
    {
        if (X[B.r][B.c] == BULLET_CHAR)
        {
            X[B.r][B.c] = ' ';

        }

    }

    int newr = B.r;
    int newc = B.c;


    if (B.dir == 'R')
    {
        newc += 5;

    }
    else if (B.dir == 'L')
    {
        newc -= 5;

    }



    if (newc < 0 || newc >= mapC || newr < 0 || newr >= mapR)
    {
        B.active = 0;
        B.r = B.c = -1;
        return 0;
    }


    if (PointInHero(newr, newc, RH, CH))
    {
        int pushDir = 0;
        if (B.dir == 'R')
        {
            pushDir = 1;
        }
        else if (B.dir == 'L')
        {
            pushDir = -1;
        }

        if (pushDir != 0)
        {
            KnockBackHero(X, RH, CH, pushDir, knockSteps, ctPowerHero);

        }

        B.active = 0;
        B.r = B.c = -1;
        return 0;
    }


    if (X[newr][newc] != ' ')
    {
        B.active = 0;
        B.r = B.c = -1;
        return 0;
    }


    B.r = newr;
    B.c = newc;


    X[B.r][B.c] = BULLET_CHAR;

    return 1;

}
void TryFireElephant(char X[][mapC], Enmey& E, int RH, int CH, EnemyBullet& B)
{

    if (E.healthy <= 0)
    {
        B.active = 0;
        B.r = -1;
        B.c = -1;
        return;
    }


    if (B.timeBul > 0)
    {
        B.timeBul--;

    }



    if (B.active == 1)
    {
        return;
    }

    if (B.timeBul > 0)
    {
        return;
    }


    int faceRight;
    if (E.dir == 1)
    {
        faceRight = 1;
    }
    else
    {
        faceRight = 0;

    }


    int frontC;
    if (faceRight == 1)
    {
        frontC = E.CE + E.hitRight;
    }

    else
    {
        frontC = E.CE;
    }



    const int MAX_RANGE = 120;
    int heroRight = CH + HERO_W + 3;

    if (faceRight == 1)
    {

        if (CH <= frontC)
        {
            return;
        }
        if (CH - frontC > MAX_RANGE)
        {
            return;
        }
    }
    else
    {

        if (heroRight >= frontC)
        {
            return;

        }
        if (frontC - heroRight > MAX_RANGE)
        {
            return;

        }
    }


    int mouthR = E.RE - 8;
    if (mouthR < RH - HERO_H)
    {
        return;
    }
    if (mouthR > RH)
    {
        return;
    }


    int startC;
    char bdir;

    if (faceRight == 1)
    {
        startC = frontC + 3;
        bdir = 'R';
    }
    else
    {
        startC = frontC - 3;
        bdir = 'L';
    }


    if (mouthR < 0 || mouthR >= mapR)
    {
        return;
    }
    if (startC < 0 || startC >= mapC)
    {
        return;
    }
    if (X[mouthR][startC] != ' ')
    {
        return;
    }


    B.r = mouthR;
    B.c = startC;
    B.dir = bdir;
    B.active = 1;
    B.timeBul = 35;

    X[B.r][B.c] = (char)249;
}


void UpdateElephantAttack(char X[][mapC], Enmey& E, int& RH, int& CH, EnemyBullet& B, int knockSteps, int& ctPowerHero)
{
    TryFireElephant(X, E, RH, CH, B);
    UpdateElephantBullet(X, B, RH, CH, knockSteps, ctPowerHero);
}

int bossMaxLazerLen = 200;
void BossLazer(char x[][mapC], int posR, int posC, int& bossFl, int& bossLen, int RH, int CH, int& ctPowerHero, int& frameCounter)
{

    int targetR = RH - (HERO_H / 2);
    int targetC = CH + (HERO_W / 2);


    const int BOSS_HIT_TOP = 49;
    const int BOSS_HIT_BOTTOM = 18;
    const int BOSS_HIT_LEFT = 0;
    const int BOSS_HIT_RIGHT = 71;

    int top = posR - BOSS_HIT_TOP;
    int bottom = posR - BOSS_HIT_BOTTOM;
    int left = posC + BOSS_HIT_LEFT;
    int right = posC + BOSS_HIT_RIGHT;

    int bossCenterC = posC + (BOSS_HIT_RIGHT / 2);

    const int TRIGGER_RANGE = 70;


    if (bossFl == 1)
    {

        if (targetC >= bossCenterC || (bossCenterC - targetC) > TRIGGER_RANGE)
        {
            bossFl = 0;
            bossLen = 0;
            frameCounter = 0;
            return;
        }
    }



    if (bossFl == 0)
    {
        if (targetC >= bossCenterC)
        {
            return;
        }

        if ((bossCenterC - targetC) > TRIGGER_RANGE)
        {
            return;
        }

        bossFl = 1;
        bossLen = 0;
    }

    if (bossFl == 0)
    {
        return;
    }

    frameCounter++;
    if (frameCounter >= 10)
    {
        ctPowerHero -= 2;
        if (ctPowerHero < 0) ctPowerHero = 0;
        frameCounter = 0;
    }


    int handR = posR - 37;
    int handC = posC + 4;


    int sr = -1;
    if (targetR >= handR)
    {
        sr = 1;
    }


    int sc = -1;
    if (targetC >= handC)
    {
        sc = 1;
    }



    int startR = handR;
    int startC = handC;

    for (int k = 0; k < 120; k++)
    {
        int nr = startR + sr;
        int nc = startC + sc;

        if (nr < 0 || nr >= mapR || nc < 0 || nc >= mapC)
        {
            break;
        }

        startR = nr;
        startC = nc;


        int insideBoss = 0;
        if (startR >= top && startR <= bottom && startC >= left && startC <= right)
        {
            insideBoss = 1;
        }


        if (insideBoss == 0)
        {
            char hit = x[startR][startC];
            if (hit == ' ' || hit == 176 || hit == 177 || hit == 178)
            {
                break;
            }
            else
            {
                bossFl = 0;
                bossLen = 0;
                frameCounter = 0;
                return;
            }
        }
    }


    int r = startR, c = startC;

    int dr = targetR - startR;
    if (dr < 0)
    {
        dr = -dr;
    }

    int dc = targetC - startC;
    if (dc < 0)
    {
        dc = -dc;
    }

    int err = dr - dc;

    bossLen = 0;

    while (1)
    {
        if (r < 0 || r >= mapR || c < 0 || c >= mapC)

        {
            break;
        }


        char hit = x[r][c];

        if (!(hit == ' ' || hit == 176 || hit == 177 || hit == 178))

        {
            break;
        }


        x[r][c] = 220;
        bossLen++;

        if (bossLen >= bossMaxLazerLen)
        {
            break;
        }


        if (r == targetR && c == targetC)
        {
            break;
        }


        int e2 = 2 * err;

        if (e2 > -dc)
        {
            err -= dc;
            r += sr;
        }

        if (e2 < dr)
        {
            err += dr;
            c += sc;
        }
    }
}

int main()
{

    char X[mapR][mapC];
    Enmey E[6];
    int N = 0;

    Diamond D[5];

    E[0].RE = mapR - 17;
    E[0].CE = 15;
    E[0].dir = 1;
    E[0].healthy = 0;
    E[0].sHealthy = E[0].healthy;




    E[2].RE = mapR - 36;
    E[2].CE = 550;
    E[2].dir = 1;
    E[2].healthy = 4;
    E[2].sHealthy = E[2].healthy;
    E[2].ctTime = 0;
    int ctWebDamage = 0;
    InitWebs();


    E[4].RE = mapR - 3;
    E[4].CE = 550;
    E[4].dir = 1;
    E[4].healthy = 7;
    E[4].ctCoin = 0;
    E[4].sHealthy = E[4].healthy;


    E[5].RE = mapR - 5;
    E[5].CE = 820;
    E[5].dir = 1;
    E[5].healthy = 10;
    E[5].sHealthy = E[5].healthy;
    int frameCounter = 0;



    E[3].RE = mapR - 57;
    E[3].CE = 555;
    E[3].dir = 1;
    E[3].healthy = 6;
    E[3].sHealthy = E[3].healthy;


    int RH = mapR - 11;
    int CH = 38;
    int dirH = 0;
    int ctJumpHero = 0;
    int jumpPower = 0;
    int jumpPowerL = 0;
    int ctPowerHero = 8;
    int ctCoinHero = 0;
    int heroIsAttached = 0;
    int ctHeroTime = 0;

    int rladder = mapR - 20;
    int cladder = 120;

    int RB = mapR - 38;
    int CB = 178;
    int heroAtBoat = 0;
    int dirBoat = 1;
    int boatPickupCD = 0;

    int rElev = (mapR - 38) - 10;
    int cElev = 700;
    int dirELev = -1;

    int elevPause = 0;
    int heroOnElevator = 0;


    int RS = mapR - 18;
    int CS = 700;
    int heroInShip = 0;
    int fCanShip = 0;
    int ctTimeShip = 0;

    int rtrap = mapR - 24;
    int ctrap = 323;
    int cmtrap = 360;
    int rmtrap = mapR - 37;
    int dirmtrap = -2;

    int dirDoor = 0;
    int rDoor = mapR + 1;
    int cDoor = 470;
    int ctTimeDoor = 0;
    int ctTimeDoor1 = 0;



    int isEnmeyDead = 0;

    int br[MAXBULLETS];
    int bc[MAXBULLETS];
    char bulletDir[MAXBULLETS];


    for (int i = 0; i < MAXBULLETS; i++)
    {
        br[i] = -1;
        bc[i] = -1;
        bulletDir[i] = ' ';
    }
    int posR, posC;
    int lazerFlag = 0;
    int lazerLen = 0;




    D[0].RD = mapR - 3;
    D[0].CD = 80;

    D[1].RD = mapR - 38;
    D[1].CD = 310;


    D[2].RD = mapR - 38;
    D[2].CD = 510;


    D[3].RD = mapR - 66;
    D[3].CD = 680;


    D[4].RD = mapR - 3;
    D[4].CD = 520;

    EnemyBullet B;
    int  eleBullet;


    int bossFl = 0;
    int bossLen = 0;




    E[0].hitTop = 15;
    E[0].hitBottom = 0;
    E[0].hitLeft = 0;
    E[0].hitRight = 41;



    E[2].hitTop = 29;
    E[2].hitBottom = 10;
    E[2].hitLeft = 0;
    E[2].hitRight = 63;


    E[4].hitTop = 15;
    E[4].hitBottom = 3;
    E[4].hitLeft = 0;
    E[4].hitRight = 68;


    E[5].hitTop = 49;
    E[5].hitBottom = 18;
    E[5].hitLeft = 0;
    E[5].hitRight = 71;


    E[3].hitTop = 28;
    E[3].hitBottom = 4;
    E[3].hitLeft = 0;
    E[3].hitRight = 63;

    while (1)
    {
        while (!_kbhit())
        {

            FillMatrxiByMyBackGround(X, isEnmeyDead);
            if (E[0].healthy > 0)
            {
                UpdateElephantAttack(X, E[0], RH, CH, B, 10, ctPowerHero);
            }
            UpdateElephant(X, E[0], isEnmeyDead, ctPowerHero);



            UpdateSpider(X, E, RH, CH);
            UpdateFallingWebs(X);


            MoveDoor(E[4], rDoor, cDoor, dirDoor, X, ctTimeDoor, ctTimeDoor1, RH, CH);


            UpdateDragon(X, E[4], RH, CH, ctPowerHero);


            for (int i = 0; i < MAXBULLETS; i++)
            {
                moveBulletmulitble(X, br[i], bc[i], bulletDir[i], E, N);
            }

            lazer(X, posR, posC, lazerFlag, lazerLen, dirH, E, N);

            if (E[2].healthy <= 0)
            {
                UpdateHeron(X, E, RH, CH, ctPowerHero);
            }

            if (E[5].healthy > 0)
            {
                BossLazer(X, E[5].RE, E[5].CE, bossFl, bossLen, RH, CH, ctPowerHero, frameCounter);
            }
            else
            {
                bossFl = 0;
                bossLen = 0;
            }
            UpdateBoss(X, E[5]);

            MoveWallTrap(rmtrap, cmtrap, dirmtrap, 324, 360);
            moveherointrap(X, RH, CH, rmtrap, cmtrap, dirmtrap);


            draWwallTrap(X, rmtrap, cmtrap);
            drawtrap(X, rtrap, ctrap);




            MoveBoat(RH, CH, RB, CB, dirBoat, heroAtBoat, boatPickupCD);
            DrawBoat(X, RB, CB);
            if (!isEnmeyDead)
            {
                DrawLadder(X, rladder, cladder);
            }

            moveElevator(rElev, dirELev, elevPause);
            moveinstelvetr(RH, CH, rElev, cElev, heroOnElevator, dirH);
            drawElevator(X, rElev, cElev);


            UpdateWebDamageOnHero(RH, CH, ctPowerHero, ctWebDamage);



            checkPlaceHero(X, RH, CH, ctJumpHero, jumpPower, jumpPowerL, dirH, heroIsAttached);
            //isHeroNearTrap(X, RH, CH, ctPowerHero);

            DrawHero(X, RH, CH, dirH);

            if (!fCanShip)
            {
                MoveSpaceship(RH, CH, RS, CS, heroInShip, heroIsAttached, fCanShip, ctTimeShip);
                DrawSpaceship(X, RS, CS);
            }


            returnLookToScreen(ctHeroTime, dirH, heroIsAttached);


            for (int i = 0; i < 5; i++)
            {
                if (D[i].alive && i != 3)
                {
                    DrawDiamond(X, D[i].RD, D[i].CD);
                }
                else
                {
                    if (E[3].healthy <= 0 && i == 3)
                    {
                        DrawDiamond(X, D[i].RD, D[i].CD);
                    }
                }

                isDiamondInRanage(RH, CH, D[i]);
            }
            isHeroDead(RH, CH, ctPowerHero, D);

            switchToNextEnmey(E[N], N);

            DispToscreen(X, RH, CH, ctPowerHero, ctCoinHero, E[N]);

        }
        char ch = _getch();
        if (heroOnElevator)
        {

            if ((RH == mapR - 38 || RH - 1 == mapR - 38) && ch == 'd')
            {
                heroOnElevator = 0;
                CH = cElev + 19;
                RH -= 2;
            }

            else if ((RH == mapR - 66 || RH - 1 == mapR - 66) && ch == 'a')
            {
                heroOnElevator = 0;
                CH = cElev - 16;
                RH -= 2;
            }
            else
            {
                ch = 0;
            }
        }
        if (!heroAtBoat)MoveHero(RH, CH, ch, dirH, X, ctJumpHero, jumpPower, jumpPowerL, heroIsAttached, rladder, cladder, br, bc, bulletDir);
        if (E[5].healthy <= 0)
        {
            break;
        }


        if (ch == 'l')
        {
            if (lazerFlag == 0)
            {
                lazerFlag = 1;
                lazerLen = 0;
                draw_lazer(X, RH, CH, dirH, posR, posC);

            }
        }

    }
    return 0;
}