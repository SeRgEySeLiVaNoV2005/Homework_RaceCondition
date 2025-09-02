#include "Data.h"

Data::Data(int val) : value(val) {}

int Data::getValue() const {
    return value;
}

void Data::setValue(int val) {
    value = val;
}

void Data::lockMutex() {
    mt.lock();
}

void Data::unlockMutex() {
    mt.unlock();
}

mutex& Data::getMutex() {
    return mt;
}

void Data::print() const {
    std::cout << "Data: " << value << std::endl;
}