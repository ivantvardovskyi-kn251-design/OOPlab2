#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <windows.h>

#include "radio.hpp"

std::ofstream out;

std::string Fmt(double v) {
    char b[32];
    std::snprintf(b, sizeof b, "%.1f", v);
    return b;
}

void Print(const std::string& s) {
    std::cout << s << "\n";
    out << s << "\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::ifstream in("input.txt");
    out.open("output.txt");
    if (!in) {
        Print("Не вдалося відкрити input.txt");
        return 1;
    }

    Radio radio;
    radio.Reset();
    Print("=== Тестування класу Radio (радіоприймач) ===");
    Print("Початковий стан: " + radio.State());

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ss(line);
        std::string cmd;
        ss >> cmd;
        bool ok = true;
        if (cmd == "STATION") {
            std::string name;
            double f;
            ss >> name >> f;
            ok = radio.AddStation(name, f);
            Print("Додано станцію " + name + " (" + Fmt(f) + " МГц): " + (ok ? "так" : "ні"));
            continue;
        } else if (cmd == "ON") radio.TurnOn();
        else if (cmd == "OFF") radio.TurnOff();
        else if (cmd == "SELECT") {
            std::string name;
            ss >> name;
            ok = radio.SelectStation(name);
            cmd += " " + name;
        } else if (cmd == "UP") ok = radio.StartTuneUp();
        else if (cmd == "DOWN") ok = radio.StartTuneDown();
        else if (cmd == "STOP") ok = radio.StopTune();
        else if (cmd == "VOL+") ok = radio.VolumeUp();
        else if (cmd == "VOL-") ok = radio.VolumeDown();
        else {
            Print("Невідома команда: " + cmd);
            continue;
        }
        Print("> " + cmd + (ok ? "" : "  (відхилено)") + "\n  " + radio.State());
    }
    Print("Результати записано у файл output.txt");
    return 0;
}
