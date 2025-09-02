#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <locale.h>
#include <Windows.h>
#include "Timer.h"

using namespace std;

mutex mt;
void DrawingPath() {
	consol_parameter::SetColor(15, 255);
	//consol_parameter::SetPosition()
	cout << " ";
	consol_parameter::SetColor(15, 0);
}
void ProgressBarManager(int lenghtProgressBar) {
	int pathTraveled = 0;
	while (pathTraveled != lenghtProgressBar) {
		this_thread::sleep_for(500ms);
		if ((rand() % 3 + 1) == 3) {
			DrawingPath();
			pathTraveled++;
		}
	}
}

void OutputResult(int numberThread, int lenghtProgressBar){//, pair<int, int> posCursor) {
	cout << endl;

	cout << " " << numberThread << " " << this_thread::get_id() << " ";
	consol_parameter::SetPosition(10, numberThread + 3);
	//consol_parameter::SetPosition(posCursor.first(), posCursor.second());
	//consol_parameter::SetPosition(0, numberThread);
	/*auto start = chrono::steady_clock::now(); */
	ProgressBarManager(lenghtProgressBar);
	/*auto end = chrono::steady_clock::now();
	chrono::duration<double> elapsedSeconds = end - start;
	cout << "  " << elapsedSeconds.count() << "s";*/
}
void InitialThread(vector<thread>& vecThread, int lenghtProgressBar) {
	lock_guard<mutex> m(mt);
	for (int i = 0; i < vecThread.size(); i++) {
		vecThread[i] = thread(OutputResult, i + 1, lenghtProgressBar);
	}
}
int main() {
	setlocale(LC_ALL, "Rus");

	int countThread, lenghtProgressBar = 30;
	cout << "¬ведите количество соревнующихс€ потоков: ";
	cin >> countThread;
	/*cout << "¬ведите дистанцию гонки: ";
	cin >> lenghtProgressBar;*/
	cout << "\n\n";
	vector<thread> vecThread(countThread);
	InitialThread(vecThread, lenghtProgressBar);
	for (auto& elemVec : vecThread) {
		elemVec.join();
	}
}