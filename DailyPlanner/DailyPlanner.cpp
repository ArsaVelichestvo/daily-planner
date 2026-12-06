#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Task {
	string title;
	string time;
	bool isDone = false;
};

void printMenu() {
	cout << "\n=== Планировщик дня ===" << endl;
	cout << "1. Добавить задачу" << endl;
	cout << "2. Показать все задачи" << endl;
	cout << "0. Выход" << endl;
	cout << "Выберите действие: ";
}

int main() {
	setlocale(LC_ALL, "Russian");

	vector<Task> tasks;
	int choice;

	while (true) {
		printMenu();
		cin >> choice;
	

		if (choice == 0) {
			cout << "До свидания!" << endl;
			break;
		} else if (choice == 1) {
			cout << "[Заглушка: добавление задачи]" << endl;
		} else if (choice == 2) {
			cout << "[Заглушка: вывод задач]" << endl;
		}
		else {
			cout << "Неверный пункт меню" << endl;
		}
	}
	return 0;
}