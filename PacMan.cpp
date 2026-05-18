#include <iostream>
#include "graphics.h"
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <cstdlib>
#include <random>

using namespace std;


int GU(bool U) {
    int g = 0;
    if (U == 0)
        g = 5;
    if (U == 1)
        g = -5;
    return g;
}
int DU(bool U) {
    int g = 0;
    if (U == 0)
        g = -5;
    if (U == 1)
        g = 5;
    return g;
}
int XY(int xy) {
    if (xy > 1000)
        xy = 0;
    if (xy < 0)
        xy = 1000;
    return xy;
}

int ar1[14] = { 900,500, 800,400, 800,450, 875,500, 800,550, 800,600, 900,500 };
int ar2[14] = { 100,500, 200,400, 200,450, 125,500, 200,550, 200,600, 100,500 };
int ar3[14] = { 500,900, 400,800, 450,800, 500,875, 550,800, 600,800, 500,900 };
int ar4[14] = { 500,100, 400,200, 450,200, 500,125, 550,200, 600,200, 500,100 };
void Ar(int ar[14]) {
    setcolor(RED);
    setfillstyle(1, RED);
    fillpoly(7, ar);
}
void grid() {
    setcolor(BLUE);
    line(0, 300, 1000, 300);
    line(0, 700, 1000, 700);
    line(300, 0, 300, 1000);
    line(700, 0, 700, 1000);
}
void Pacman(int x, int y, int g, int d) {
    setcolor(YELLOW);
    setfillstyle(1, YELLOW);
    pieslice(x, y, g, d, 50);
}
void Title() {
    setcolor(YELLOW);
    settextstyle(COMPLEX_FONT, 0, 5);
    outtextxy(50, 10, "PAC-MAN");
}

void Dot(int x, int y) {
    setcolor(WHITE);
    setfillstyle(1, WHITE);
    pieslice(x, y, 0, 360, 20);
}
int Dotp() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 1000);
    int n = dist(gen);
    return n;
}
bool Coll(int xP, int yP, int xD, int yD) {
    int p1 = xP - xD;
    if (p1 < 0)
        p1 *= -1;

    int p2 = xD - xP;
    if (p2 < 0)
        p2 *= -1;

    int p3 = yP - yD;
    if (p3 < 0)
        p3 *= -1;

    int p4 = yD - yP;
    if (p4 < 0)
        p4 *= -1;


    if ((p1<=50 || p2<=50) && (p3<=50 || p4<=50))
        return 1;
    return 0;
}

int main() {

    initwindow(1000, 1000);

    int gU = 5;
    int dU = 355;
    bool Us = 0;
    int c = 0;

    int x = 500;
    int y = 500;

    int xP = 10;
    int yP = 0;

    int xD = 0;
    int yD = 0;
    bool is = 0;

    while (true) {
        cleardevice();

        grid();
        Ar(ar1);
        Ar(ar2);
        Ar(ar3);
        Ar(ar4);
        Title();

        if (is == 0) {
            xD = Dotp();
            yD = Dotp();
            is = 1;
        }
        Dot(xD, yD);

        gU = gU + GU(Us);
        dU = dU + DU(Us);
        c++;

        if (ismouseclick(WM_LBUTTONDOWN)) {
            int xi = mousex();
            int yi = mousey();
            if (xi >= 300 && xi <= 700 && yi <= 300) {
                xP = 0;
                yP = -10;
                gU = 95;
                dU = 85;
                c = 0;
                Us = 0;
            }
            if (xi >= 300 && xi <= 700 && yi >= 700) {
                xP = 0;
                yP = 10;
                gU = 275;
                dU = 265;
                c = 0;
                Us = 0;
            }
            if (yi >= 300 && yi <= 700 && xi >= 700) {
                xP = 10;
                yP = 0;
                gU = 5;
                dU = 355;
                c = 0;
                Us = 0;
            }
            if (yi >= 300 && yi <= 700 && xi <= 300) {
                xP = -10;
                yP = 0;
                gU = 185;
                dU = 175;
                c = 0;
                Us = 0;
            }
            clearmouseclick(WM_LBUTTONDOWN);
        }

        x += xP;
        x = XY(x);
        y += yP;
        y = XY(y);

        Pacman(x, y, gU, dU);

        if (c == 10 && Us == 0) {
            Us = 1;
            c = 0;
        }
        if (c == 10 && Us == 1) {
            Us = 0;
            c = 0;
        }

        
        if(is==1)
            if (Coll(x, y, xD, yD) == 1)
                is = 0;

        delay(50);
    }

    return 0;
}