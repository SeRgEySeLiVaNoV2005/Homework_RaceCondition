#include <locale.h>
#include "Data.h"



void swapValues(Data& obj1, Data& obj2) {
    lock_guard<mutex> lock1(obj1.getMutex(), adopt_lock);
    lock_guard<mutex> lock2(obj2.getMutex(), adopt_lock);
    int temp = obj1.getValue();
    obj1.setValue(obj2.getValue());
    obj2.setValue(temp);
}


void swapWithLock(Data& obj1, Data& obj2) {
    std::lock(obj1.getMutex(), obj2.getMutex());
    lock_guard<mutex> lockA(obj1.getMutex(), adopt_lock);
    lock_guard<mutex> lockB(obj2.getMutex(), adopt_lock);

    int temp = obj1.getValue();
    obj1.setValue(obj2.getValue());
    obj2.setValue(temp);
}

void swapWithScopedLock(Data& obj1, Data& obj2) {
    scoped_lock lock(obj1.getMutex(), obj2.getMutex());

    int temp = obj1.getValue();
    obj1.setValue(obj2.getValue());
    obj2.setValue(temp);
}

void swapWithUniqueLock(Data& obj1, Data& obj2) {
    unique_lock<mutex> lockA(obj1.getMutex(), defer_lock);
    unique_lock<mutex> lockB(obj2.getMutex(), defer_lock);

    lock(lockA, lockB);

    int temp = obj1.getValue();
    obj1.setValue(obj2.getValue());
    obj2.setValue(temp);
}

int main() {
    setlocale(LC_ALL, "Rus");
    Data data1(10);
    Data data2(20);

    cout << "Перед функцией swap:" << std::endl;
    data1.print();
    data2.print();

    // Использование разных версий swap
    swapWithLock(data1, data2);
    cout << "\nПосле функции swapWithLock:" << std::endl;
    data1.print();
    data2.print();

    swapWithScopedLock(data1, data2);
    cout << "\nПосле функции swapWithScopedLock:" << std::endl;
    data1.print();
    data2.print();

    swapWithUniqueLock(data1, data2);
    cout << "\nПосле функции swapWithUniqueLock:" << std::endl;
    data1.print();
    data2.print();

    return 0;
}