#pragma once
#include <iostream>
#include <mutex>

using namespace std;

class Data {
private:
    int value;
    mutex mt;

public:
    // Конструкторы
    Data(int val = 0);

    // Методы доступа к данным
    int getValue() const;

    void setValue(int val);

    // Методы для работы с мьютексом
    void lockMutex();

    void unlockMutex();

    mutex& getMutex();

    void print() const;
};