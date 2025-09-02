//#include <iostream>
//#include <thread>
//#include <chrono>
//#include <locale.h>
//#include <atomic>
//#include "Timer.h"
//using namespace std;
//
//atomic<int> countClient;
//
//
//void ClientManager(int& maxCount) {
//	while (countClient != maxCount) {
//		this_thread::sleep_for(1s);
//		countClient++;
//		cout << "Клиент добавился в очередь. В данный момент в очереди " << countClient << " из максимально возможных " << maxCount << endl;
//	}
//}
//
//void OperatorManager(int& maxCount) {
//	while (countClient != 0) {
//		this_thread::sleep_for(2s);
//		countClient--;
//		cout << "Оператор удалил клиента из очереди. В данный момент в очереди " << countClient << " из максимально возможных " << maxCount << endl;
//	}
//}
//
//
//int main_1() {
//	setlocale(LC_ALL, "Rus");
//	int maxCountClient;
//		cout << "Введите максимальное количество клиентов: ";
//	cin >> maxCountClient;
//	countClient.store(0);
//	thread clientM(ClientManager, ref(maxCountClient));
//	this_thread::sleep_for(1s);
//	thread operatorM(OperatorManager, ref(maxCountClient));
//	clientM.join();
//	operatorM.join();
//	return 0;
//}