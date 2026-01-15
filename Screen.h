#pragma once
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <string>
#include "Point.h"
#define WALL_TYPES 5 //arz added


using std::cout, std::endl, std::string, std::ifstream;

class Screen {
public:
    enum { MAX_X = 80, MAX_Y = 25, LEVELS = 6, RIDDLES = 2};
    int curr_lvl = 0;
    char screen[LEVELS + 1][MAX_Y][MAX_X + 1];
    string riddles[RIDDLES];

    Screen() {
        initScreen_fromFile();
        initRiddles_fromFile();
    }


    void initScreen_fromFile() {
        string fileNames[LEVELS] = {
            "adv-world_00.txt",
            "adv-world_01.txt",
            "adv-world_02.txt",
            "adv-world_03.txt",
            "adv-world_04.txt",
            "adv-world_05.txt"
        };

        for (int lvl = 0; lvl < LEVELS; lvl++) {
            ifstream inFile(fileNames[lvl]);

            if (!inFile) {
                cout << "Failed to open file: " << fileNames[lvl] << endl;
                continue;
            }

            string line;
            int y = 0;

            while (getline(inFile, line) && y < MAX_Y) {
                strncpy_s(
                    screen[lvl][y],
                    MAX_X + 1,
                    line.c_str(), 
                    _TRUNCATE
                );
                y++;
            }

            inFile.close();
        }
    }

    //riddles related
    void initRiddles_fromFile();
    const char* get_riddle(int index)
    {
        return riddles[index].c_str();
    }

    //print specifice level
    char show_menu() const;
    char show_instructios() const;
    char show_pause() const;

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

