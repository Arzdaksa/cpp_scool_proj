#pragma once
#include <cstdio>
#include <cstring>

// Simple validator for checking game results in -silent mode
class ResultValidator {
private:
    struct Event {
    char line[512]; // Full event line from file
    int cycle;      // Extracted cycle number
    char type[32];  // Event type (SCREEN, LIFE, RIDDLE, END)
    };

    Event expected[100]; // Max 100 events
    int total_events;
    int current_index;
    bool failed;
    char error_msg[512];

public:
    ResultValidator() {
        total_events = 0;
        current_index = 0;
        failed = false;
        error_msg[0] = '\0';
    }

    bool loadFromFile(const char *filename);
    void checkEvent(const char *actual);
    void printResult();
    bool hasFailed() { return failed; }
};
