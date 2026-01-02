#pragma once
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include "Point.h"
#define WALL_TYPES 5 //arz added


using std::cout, std::endl;

class Screen {
public:
    enum { MAX_X = 80, MAX_Y = 25, LEVELS = 5};
private:
    int curr_lvl = 0;

    const char originalScreen[LEVELS][MAX_Y][MAX_X + 1] =
    {
        // ---------------------- LEVEL 0 ----------------------
        {
            "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW$WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW",
            "WWW                                                                          WWW",
            "WWW                         @@@@@ @@@@@ @    @ @@@@@                         WWW",
            "WWW                           @   @      @  @    @                           WWW",
            "WWW                           @   @@@@@   @@     @                           WWW",
            "WWW                           @   @      @  @    @                           WWW",
            "WWW                           @   @@@@@ @    @   @                           WWW",
            "WWW                                                                          WWW",
            "WWW             @   @@@   @   @ @@@@@ @   @ @@@@@ @   @ @@@@@ @@@@@          WWW",
            "WWW            @ @  @  @  @   @ @     @@  @   @   @   @ @   @ @              WWW",
            "WWW           @   @ @   @ @   @ @@@@@ @ @ @   @   @   @ @@@@@ @@@@@          WWW",
            "WWW           @@@@@ @  @   @ @  @     @  @@   @   @   @ @  @  @              WWW",
            "WWW           @   @ @@@     @   @@@@@ @   @   @   @@@@@ @   @ @@@@@          WWW",
            "WWW                                                                          WWW",
            "WWW                                                                          WWW",
            "WWW                                                                          WWW",
            "WWW                                  Menu:                                   WWW",
            "WWW                              1) Start Game                               WWW",
            "WWW                                                                          WWW",
            "WWW                             2) Instructions                              WWW",
            "WWW                                                                          WWW",
            "WWW                              3) Exit Game                                WWW",
            "WWW                                                                          WWW",
            "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW",
            "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW"
        },

        // ---------------------- LEVEL 1 ----------------------
        {
            "WWWWWWWWWWWWWWWWWWWWWWWWWWWWW                           WWWWWWWWWWWWWWWWWWWWWWW",
            "WWWWW   WWWWWW   WWWWWWWWWWWW      WWWWWWWWWWWWWWW      WWWWWW   WWWWWWWWWWWWWW",
            "WWW       WWWW       WWWWWWWW      WWWWW     WWWWW           WW    WWWWWWWWWWWW",
            "WWWWWWWWW   WWWWWWWWWWWWWWW      WWWWWW   WWWWWWWW            WWWWW   WWWWWWWWW",
            "WWW   WWWW   WWW               WWWWW    WWWW     WWWW    WWW   WWWWW     WWWWWW",
            "WWW   WWWW   WWW   WWWWWWWWWWWWWW    WWWWWW   WWW   WWW   WWWW   WWWWWWW   WWWW",
            "WWW        WWW             WWWWWW      WWWW         WWW        WW           WWW",
            "WWWWWWWW   WWW   WWWWWW    WWWWWW   WWWWWWW     WWWWWWW   WWWWWWWW       WWWWWW",
            "WWW              WWWWWW             WWWWWWW        WWWW     WWWW     WWWWWWWWWW",
            "WWWWWWW   WWWW   WWWWWWWWWWWWWWW     WWWWWW   WWWWWWWWWWW   WWWW    WWWWWWWWWWW",
            "WWWWWW      WWW         WWWWW       WWWWWWW         WWWWW          WWW     WWWW",
            "WWWWWW   WWWWWW   WWWWW   WWW      WWWWWWW   WWW   WWWWWWWWW     WWWWWW   WWWWW",
            "WWW      WWWWWW           WWW    WWWWWWWW    WWW                   WW      WWWW",
            "WWW   WWWWWWWWWWWWWWW   WWWWWWWWWWWWWWWWWW   WWW    WWWWW    WWW    WWWWWWWWWWW",
            "WWW   WWW        WWWW      WWWWWWWW         WWWW      WWW   WWWW         WWWWWW",
            "WWWWWWWWW   WWW   WWWWWWW   WWWWWWWWWW   WWWWWWWWW    WWW   WWW   WWWW   WWWWWW",
            "WWWWWWW      WW                                 WWW         WWW   WWWW   WWWWWW",
            "WWWWWWW      WWWWWWWWWWWWWWWW   WWWWWWWWWWW     WWWWWWWWWWWWWWW     WWW   WWWWW",
            "WWW      WWWWWWW        WWWWW         WWWWWW           WWW          WW    WWWWW",
            "WWW   WWWWWWW      WWWWWWWWWWWWWWWW   WWWWWWWWWWWWW    WWWWWWWWWWWWW    WWWWWWW",
            "WWW                  WWWW      WWWWWWWWW     WWWWWW           WWWWWWWW   WWWWWW",
            "WWWWWWWWWWWWWWWWW   WWWWWWW   WWWWWWWWWW   WWW       WWWWWW    WWWWWW   WWWWWWW",
            "WWW                WWWWWWW           WWWWWW       WWWWWWWWW                   W",
            "WW                                   WWWWWW                                  WW",
            "WWWWWWWWWW     WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW      WWWWWWWWWWWWW"
        },

        // ---------------------- LEVEL 2 ----------------------
        {
            "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW2222222222WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW",
            "WWWWWW                                                                    WWWWWW",
            "WWWWWW                                                                    WWWWWW",
            "WWWWWW                                                                    WWWWWW",
            "WWWWWW                                                                    WWWWWW",
            "WWWWWW                                                                    WWWWWW",
            "WWWWWW                                                                    WWWWWW",
            "WWWWWW                                                                    WWWWWW",
            "WWWWWW                                                                    WWWWWW",
            "WWWWWW                                                                    WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWW              !                  WW               !                 WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWW                                 WW                                 WWWWWW",
            "WWWWWWWWWW       WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW      WWWWWWWWWWWWW",
            "WWWWWWWWWW       WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW      WWWWWWWWWWWWW"
        },

        // ---------------------- LEVEL 3 ----------------------
        {
            "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW",
            "WWWW          WWWWW        WWWWW         WWWWW        WWWWW               WWWWWW",
            "WWWW          W   W        W   W         W   W        W   W               WWWWWW",
            "WWWW          W   W        W   W         W   W        W   W               WWWWWW",
            "WWWW          W   W        W   W  <      W   W  <     W   W  <            WWWWWW",
            "WWWW####                   W   W         W   W        W   W                   WW",
            "WWWW          W   W        W   W         W   W        W   W                   WW",
            "WWWW          W   W        W   W         W   W        W   W                   WW",
            "WWWW          W   W####                  W   W        W   W  <            WWWWWW",
            "WWWW          W   W        W   W         W   W        W   W               WWWWWW",
            "WWWW          W   W        W   W         W   W        W   W                     ",
            "WWWW          W   W        W   W         W   W        W   W                     ",
            "WWWW          W   W <      W   W  <      W   W        W   W  <                  ",
            "WWWW          W   W        W   W         W   W        W   W                     ",
            "WWWW          W   W        W   W         W   W        W   W                     ",
            "WWWW          W   W        W   W         W   W        W   W               WWWWWW",
            "WWWW          W   W        W   W####                  W   W  <            WWWWWW",
            "WWWW          W   W        W   W         W   W        W   W                   WW",
            "WWWW          W   W        W   W         W   W        W   W                   WW",
            "WWWW <        W   W        W   W         W   W        W   W                   WW",
            "WWWW     #    W   W        W   W  <      W   W  <     W   W  <            WWWWWW",
            "WWWW     #    W   W        W   W         W   W        W   W               WWWWWW",
            "WWWW     #    W   W        W   W         W   W        W   W               WWWWWW",
            "WWWW     #    W   W        W   W         W   W        W   W               WWWWWW",
            "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW"
        },

        // ---------------------- LEVEL 4 ----------------------
        {
            "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW$WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW",
            "W                                                                              W",
            "W                                 Instructions                                 W",
            "W                                ~~~~~~~~~~~~~~                                W",
            "W                                                                              W",
            "W         Player1                                              Player2         W",
            "W        ~~~~~~~~~                                            ~~~~~~~~~        W",
            "W        Body: $                                              Body: &          W",
            "W        Keys: 'WDXASE'                                       Keys: 'ILMJKU'   W",
            "W                                                                              W",
            "W                                    Guide:                                    W",
            "W                                   ~~~~~~~~                                   W",
            "W   1) In order to win, the two players must play together                     W",
            "W   2) At any point you can press 'ESC' for Instructions or 'H' to reset game  W",
            "W   3) To break obstacles '*' you need to be charged by a spring               W",
            "W   4) To use a spring you need to fully charge it                             W",
            "W   5) To toggle a lever you need to move over the lever                       W",
            "W                                                                              W",
            "W                                    Chars:                                    W",
            "W                                   ~~~~~~~~                                   W",
            "W       Teleporter: '<'                        Lever: '\\' -> Off or '/' -> On  W",
            "W       Obstacles to break: '*'                Door: Num of level is the door  W",
            "W                                                                              W",
            "W                                                                              W",
            "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW"
        }
    };

    char screen[LEVELS + 1][MAX_Y][MAX_X + 1];

    void initScreen() {
        for (int lvl = 0; lvl < LEVELS; lvl++) {
            for (int y = 0; y < MAX_Y; y++)
            {
                strcpy_s(screen[lvl][y], originalScreen[lvl][y]);
            }
        }
    }

public:

    Screen() {
        initScreen();
    }

    //print specifice level
    char show_menu() const;
    char show_instructios() const;

    void draw(int lvl_num) const;

    char getCharAt(const Point& p) const {
        return screen[curr_lvl][p.getY()][p.getX()];
    }

    void changeCharAt(Point& p, char n_char)
    {
        screen[curr_lvl][p.getY()][p.getX()] = n_char;
    }

    void update_curr_lvl(int lvl)
    {
        curr_lvl = lvl;
    }

    int get_lvl() const
    {
        return curr_lvl;
    }


    bool isWall(const Point& p) const { //arz added
        char temp = getCharAt(p);
        char walls[WALL_TYPES] = { 'W', '*', '1', '2', '3' };
        char p_char = getCharAt(p);

        for (int i = 0; i < WALL_TYPES; i++)
        {
            if (p_char == walls[i])
                return true;
        }
        
        return false;
    }
};

