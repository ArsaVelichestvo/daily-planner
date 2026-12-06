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

void addTask(vector<Task>& tasks) {
	Task newTask;
	cin.ignore();
	cout << "Введите название задачи: ";
	getline(cin, newTask.title);
	cout << "Введите время задачи (например, 14:30): ";
	getline(cin, newTask.time);
	newTask.isDone = false;

	tasks.push_back(newTask);
	cout << "Задача успешно добавлена!" << endl;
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
			addTask(tasks);
		} else if (choice == 2) {
			cout << "[Заглушка: вывод задач]" << endl;
		}
		else {
			cout << "Неверный пункт меню" << endl;
		}
	}
	return 0;
}