#define _CRT_SECURE_NO_WARNINGS
#include "ResultValidator.h"
#include <cstdio>
#include <cstring>

bool ResultValidator::loadFromFile(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        strcpy(error_msg, "Could not open file.result");
        failed = true;
        return false;
    }

    char line[512];
    total_events = 0;

    while (fgets(line, sizeof(line), f) && total_events < 100) {
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r')
            continue;

        // Strip trailing newlines
        int len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[len - 1] = '\0';
            len--;
        }

        if (len == 0)
            continue;

        strcpy(expected[total_events].line, line);

        // Parse type and cycle based on event format
        char type[32];
        sscanf(line, "%s", type);
        strcpy(expected[total_events].type, type);

        // Different formats have cycle in different positions
        if (strcmp(type, "LIFE") == 0) {
            // LIFE P1 342 BEFORE 3 AFTER 2
            char player[8];
            sscanf(line, "%*s %s %d", player, &expected[total_events].cycle);
        } else if (strcmp(type, "SCREEN") == 0 || strcmp(type, "RIDDLE") == 0 ||
                    strcmp(type, "END") == 0) {
            // SCREEN 100 2
            // RIDDLE 234 0 "text" 5 CORRECT
            // END 1523 SCORE 0
            sscanf(line, "%*s %d", &expected[total_events].cycle);
        }

        total_events++;
    }

    fclose(f);
    return true;
}

void ResultValidator::checkEvent(const char *actual) {
  if (failed)
    return;

  char actual_type[32];
  int actual_cycle;

  // Parse type first
  sscanf(actual, "%s", actual_type);

  // Parse cycle based on event type
  if (strcmp(actual_type, "LIFE") == 0) {
    char player[8];
    sscanf(actual, "%*s %s %d", player, &actual_cycle);
  } else {
    sscanf(actual, "%*s %d", &actual_cycle);
  }

  if (current_index >= total_events) {
    sprintf(error_msg, "Unexpected event: %s", actual);
    failed = true;
    return;
  }

  Event &exp = expected[current_index];

  if (strcmp(actual_type, exp.type) != 0) {
    sprintf(error_msg, "Expected %s event, got %s event", exp.type,
            actual_type);
    failed = true;
    return;
  }

  if (actual_cycle != exp.cycle) {
    sprintf(error_msg, "%s event: expected at cycle %d, got cycle %d", exp.type,
            exp.cycle, actual_cycle);
    failed = true;
    return;
  }

  // For riddles, check full match
  if (strcmp(exp.type, "RIDDLE") == 0) {
    if (strcmp(actual, exp.line) != 0) {
      sprintf(error_msg, "Riddle mismatch at cycle %d\nExpected: %s\nGot: %s",
              exp.cycle, exp.line, actual);
      failed = true;
      return;
    }
  } else if (strcmp(exp.type, "SCREEN") == 0) {
    int exp_screen, actual_screen;
    sscanf(exp.line, "SCREEN %*d %d", &exp_screen);
    sscanf(actual, "SCREEN %*d %d", &actual_screen);
    if (exp_screen != actual_screen) {
      sprintf(
          error_msg,
          "Screen transition at cycle %d: expected screen %d, got screen %d",
          exp.cycle, exp_screen, actual_screen);
      failed = true;
      return;
    }
  }

  current_index++;
}

void ResultValidator::printResult() {
  if (failed) {
    printf("TEST FAILED\n");
    printf("Reason: %s\n", error_msg);
  } else if (current_index < total_events) {
    printf("TEST FAILED\n");
    printf("Reason: Missing expected event: %s\n",
           expected[current_index].line);
  } else {
    printf("TEST PASSED\n");
  }
}
