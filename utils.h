#ifndef UTILS_H
#define UTILS_H

#include <string>
const std::string RESET   = "\033[0m";
const std::string BOLD    = "\033[1m";
const std::string RED     = "\033[38;2;255;20;60m"; 
const std::string GREEN   = "\033[38;2;57;255;20m";
const std::string YELLOW  = "\033[38;2;255;255;0m";
const std::string BLUE    = "\033[38;2;0;100;255m";
const std::string MAGENTA = "\033[38;2;255;0;255m";
const std::string CYAN    = "\033[38;2;0;255;255m";
const std::string WHITE   = "\033[38;2;255;255;255m"; 

std::string getHiddenInput();
bool isValidPassword(const std::string& pw);
void printTypewriter(const std::string& text, int delay_ms = 15);
void printGradientTypewriter(const std::string& text, int r1, int g1, int b1, int r2, int g2, int b2, int delayMs = 15);

#endif
