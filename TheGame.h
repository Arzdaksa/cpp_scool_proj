#pragma once
#include "Lever.h"
#include "Player.h"
#include "Point.h"
#include "Screen.h"
#include "Teleport.h"

#include "Bomb.h"
#include <vector>

// Forward declaration of GameMode (defined in Main.cpp)
enum GameMode { MODE_NORMAL, MODE_SAVE, MODE_LOAD, MODE_LOAD_SILENT };

#include "ResultValidator.h"

class TheGame {
  Screen main_screen;
  int game_level;
  GameMode game_mode;
  int game_cycle;
  int level_start_cycle; // Tracks when the current level started
  int game_score;
  int p1_prev_lives;
  int p2_prev_lives;
  Player p1, p2;
  std::vector<Bomb> activeBombs;

  void handleExplosion(Point center);
  int calculateLevelScore(int level_cycles);

  //file name that user want to play by
  const char* stepsFile_name = "test1.steps";
  const char* resultFile_name = "test1.result";

  // Recording/Playback infrastructure
  ResultValidator validator;

public:
  TheGame(GameMode mode = MODE_NORMAL)
      : main_screen(), game_level(0), game_mode(mode), game_cycle(0),
        game_score(0), p1_prev_lives(3), p2_prev_lives(3),
        p1(game_level, main_screen, '$', "wdxase"),
        p2(game_level, main_screen, '&', "ilmjko") {}

  void init();
  void run();

private:
  bool game_engine();
  bool game_engine_lvl1();
  bool game_engine_lvl2();
  bool game_engine_lvl3();

  void spring_logic(Player &pl);
  void torchAndSum_logic(Player &p, Lever &lev, int &sum, int value,
                         int leverS_index);

  void check_teleporter(Player &p);

  void printPlayers_data(Player &p1, Player &p2);

  // Recording/Playback methods
  void recordStep(int cycle, char key);
  void recordResult(const char *resultLine);
  bool loadNextStep(int &cycle, char &key);
  void closeFiles();
};
