#include "Player.h"
#include "Screen.h"
#include "TheGame.h"
#include "utils.h"
#include <conio.h>
#include <cstring>
#include <iostream>
#include <windows.h>

GameMode parseArgs(int argc, char *argv[]) {
  bool hasSave = false;
  bool hasLoad = false;
  bool hasSilent = false;

  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-save") == 0)
      hasSave = true;
    else if (strcmp(argv[i], "-load") == 0)
      hasLoad = true;
    else if (strcmp(argv[i], "-silent") == 0)
      hasSilent = true;
  }

  // Silent only valid with load
  if (hasSilent && !hasLoad)
    hasSilent = false;

  // Load takes precedence over save
  if (hasLoad && hasSilent)
    return MODE_LOAD_SILENT;
  else if (hasLoad)
    return MODE_LOAD;
  else if (hasSave)
    return MODE_SAVE;
  else
    return MODE_NORMAL;
}

int main(int argc, char *argv[]) {
  GameMode mode = parseArgs(argc, argv);
  TheGame epic(mode);
  epic.init();
  return 0;
}