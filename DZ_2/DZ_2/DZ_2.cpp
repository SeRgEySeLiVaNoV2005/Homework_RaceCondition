#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>
#include <vector>
#include <string>
#include "Timer.h"
#include <Windows.h>
#include <random>
#include <locale.h>

using namespace std;

mutex m;

int generateRandomNumber(int min, int max) {
	thread_local std::mt19937 gen(std::random_device{}());
	std::uniform_int_distribution<> distrib(min, max);
	return distrib(gen);
}

void Draw(int x, int y) {
	lock_guard<mutex> lock(m);
	consol_parameter::SetColor(255, 255);
	consol_parameter::SetPosition(x, y);
	cout << " ";
	consol_parameter::SetColor(15, 0);
}

void ProgressBarManager(int lenghtRace, int numberThread) {
	int pathTraveled = 0;
	int randomInRange;
	consol_parameter::SetPosition(0, numberThread);
	cout << numberThread << "   " << this_thread::get_id() << "   ";
	auto start = chrono::steady_clock::now();
	while (pathTraveled < lenghtRace) {
		randomInRange = generateRandomNumber(0, 2000);
		this_thread::sleep_for(chrono::milliseconds(randomInRange));
		Draw(15 + pathTraveled, numberThread);
		randomInRange = generateRandomNumber(0, 2000);
		this_thread::sleep_for(chrono::milliseconds(randomInRange));
		pathTraveled++;
	}
	auto end = chrono::steady_clock::now();
	chrono::duration<double> time = end - start;
	consol_parameter::SetPosition(15 + pathTraveled, numberThread);
	cout << "  " << time.count() << "s";
}

void CreateThreads(vector<thread>& vecThread, int lenghtRace) {
	for (int i = 0; i < vecThread.size(); i++) {
		vecThread[i] = thread(ProgressBarManager,lenghtRace, i + 1);
		this_thread::sleep_for(20ms);
	}
}

int main(){
	setlocale(LC_ALL, "Rus");
	srand(time(nullptr));
	cout << "Введите число потоков: ";
	int countThread;
	cin >> countThread;
	cout << "Хорошо, информация обрабатывается...";
	this_thread::sleep_for(2s);
	system("cls");
	int lengthRace = 20;
	vector<thread> vecThread(countThread);
	cout << "#   " << " ID" << "            Progress Bar";
	CreateThreads(vecThread, lengthRace);
	for (auto& elem : vecThread) {
		elem.join();
	}
	consol_parameter::SetPosition(0, countThread + 2);
	return 1;
}
