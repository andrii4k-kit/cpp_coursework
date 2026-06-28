#include "ConsoleCalculator.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
using namespace std;

double Addition(double a, double b) {
  return a + b;
}
double Subtraktion(double a, double b) {
  return a - b;
}
double Multiplikation(double a, double b) {
  return a * b;
}
double Division(double a, double b) {
  return a / b;
}
void calculator() {
  string input;
  cout << "Fuehre Operationen aus\n";
  double ergebnis = 0;

  while(true) {
    double a = 0, b = 0;
    bool hatA = false;
    char op = 0;

    cout << "deine 1. Zahl (oder 'exit'): ";

    getline(cin, input);
    if (input == "exit") break;
    if (input == "clear") {
      ergebnis = 0;
      cout << "Ergebnis zurückgesetzt.\n";
      continue;
    }




    stringstream(input) >> a;

    cout << "deine Operation:\n";
    getline(cin, input);
    if (input == "exit") break;
    if (input == "clear") {
      ergebnis = 0;
      cout << "Ergebnis zurückgesetzt.\n";
      continue;
    }
    stringstream(input) >> op;

    cout << "deine 2. Zahl:\n";
    getline(cin, input);
    if (input == "exit") break;
    if (input == "clear") {
      ergebnis = 0;
      cout << "Ergebnis zurückgesetzt.\n";
      continue;
    }
    stringstream(input) >> b;

    switch (op) {
      case '+': ergebnis = Addition(a, b); break;
      case '-': ergebnis = Subtraktion(a, b); break;
      case '*': ergebnis = Multiplikation(a, b); break;
      case '/': ergebnis = b != 0 ? Division(a, b) : 0; break;
      default:
        cout << "Kein gültiger Operator gefunden!" << endl;
    }
    cout << "Ergebnis: " <<ergebnis << endl;


    }
  }