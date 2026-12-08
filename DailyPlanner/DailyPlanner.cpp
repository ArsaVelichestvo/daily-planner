#include <iostream>
#include <vector>
#include <string>
#include <windows.h>
#include <cctype>
#include <fstream>
#include <algorithm>

using namespace std;

struct Subtask {
	string title;
	bool isDone = false;
};

struct Task {
	string title;
	string time;
	bool isDone = false;
	vector<Subtask> subtasks;
};

void printMenu() {
	cout << "\n=== Планировщик дня ===" << endl;
	cout << "1. Добавить задачу" << endl;
	cout << "2. Добавить подзадачу" << endl;
	cout << "3. Показать все задачи" << endl;
	cout << "4. Изменить статус задачи/подзадачи" << endl;
	cout << "5. Удалить задачу/подзадачу" << endl;
	cout << "6. Статистика за день" << endl;
	cout << "0. Выход" << endl;
}

bool isValidTime(const string& t) {
	if (t.length() != 5 || t[2] != ':') {
		return false;
	}
	if (!isdigit(t[0]) || !isdigit(t[1]) || !isdigit(t[3]) || !isdigit(t[4])) {
		return false;
	}
	int hours = (t[0] - '0') * 10 + (t[1] - '0');
	int minutes = (t[3] - '0') * 10 + (t[4] - '0');

	return (hours >= 0 && hours <= 23) && (minutes >= 0 && minutes <= 59);
}

void sortTasksByTime(vector<Task>& tasks) {
	sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) {
		return a.time < b.time;
		});
}

void addTask(vector<Task>& tasks) {
	Task newTask;
	cout << "Введите название задачи: ";
	getline(cin, newTask.title);
	while (true) {
		cout << "Введите время (ЧЧ:ММ, например 14:30): ";
		getline(cin, newTask.time);
		if (isValidTime(newTask.time)) {
			break;
		}
		cout << "Ошибка! Введите корректное время в формате ЧЧ:ММ (от 00:00 до 23:59)." << endl;
	}

	tasks.push_back(newTask);
	sortTasksByTime(tasks);
	cout << "Задача успешно добавлена!" << endl;
}

void showTasks(const vector<Task>& tasks) {
	if (tasks.empty()) {
		cout << "Список задач пуст." << endl;
		return;
	}
	cout << "\n--- Ваши задачи ---" << endl;
	for (size_t i = 0; i < tasks.size(); ++i) {
		string status = tasks[i].isDone ? "[X]" : "[ ]";
		cout << i + 1 << ". " << status << " [" << tasks[i].time << "] " << tasks[i].title << endl;

		for (size_t j = 0; j < tasks[i].subtasks.size(); ++j) {
			string subStatus = tasks[i].subtasks[j].isDone ? "[X]" : "[ ]";
			cout << "  -> " << i + 1 << "." << j + 1 << " " << subStatus << " " << tasks[i].subtasks[j].title << endl;
		}
	}
}

void saveTasks(const vector<Task>& tasks, const string& filename = "tasks.txt") {
	ofstream outFile(filename);
	if (!outFile.is_open()) {
		cout << "Ошибка: не удалось открыть файл для сохранения!" << endl;
		return;
	}

	outFile << tasks.size() << endl;
	for (size_t i = 0; i < tasks.size(); ++i) {
		outFile << tasks[i].title << endl;
		outFile << tasks[i].time << endl;
		outFile << tasks[i].isDone << endl;
		outFile << tasks[i].subtasks.size() << endl;

		for (size_t j = 0; j < tasks[i].subtasks.size(); ++j) {
			outFile << tasks[i].subtasks[j].title << endl;
			outFile << tasks[i].subtasks[j].isDone << endl;
		}
	}
	outFile.close();
}

void loadTasks(vector<Task>& tasks, const string& filename = "tasks.txt") {
	ifstream inFile(filename);
	if (!inFile.is_open()) {
		return;
	}

	tasks.clear();
	size_t taskCount = 0;
	if (!(inFile >> taskCount)) {
		return;
	}
	inFile.ignore();

	for (size_t i = 0; i < taskCount; ++i) {
		Task t;
		getline(inFile, t.title);
		getline(inFile, t.time);
		inFile >> t.isDone;

		size_t subCount = 0;
		inFile >> subCount;
		inFile.ignore();

		for (size_t j = 0; j < subCount; ++j) {
			Subtask sub;
			getline(inFile, sub.title);
			inFile >> sub.isDone;
			inFile.ignore();
			t.subtasks.push_back(sub);
		}
		tasks.push_back(t);
	}
	sortTasksByTime(tasks);
	inFile.close();
}

int readInt(const string& prompt) {
	int value;
	while (true) {
		cout << prompt;
		cin >> value;

		if (!cin.fail() && cin.peek() == '\n') {
			cin.ignore();
			return value;
		}

		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Ошибка! Введите целое число без точек и букв." << endl;
	}
}

void addSubtask(vector<Task>& tasks) {
	if (tasks.empty()) {
		cout << "Сначала создайте хотя бы одну задачу!" << endl;
		return;
	}

	int taskNum = readInt("Введите номер задачи для добавления подзадачи: ");

	if (taskNum < 1 || taskNum > static_cast<int>(tasks.size())) {
		cout << "Неверный номер задачи!" << endl;
		return;
	}

	Subtask newSub;
	cout << "Введите название подзадачи: ";
	getline(cin, newSub.title);

	tasks[taskNum - 1].subtasks.push_back(newSub);
	cout << "Подзадача успешно добавлена!" << endl;
}

void toggleTaskStatus(vector<Task>& tasks) {
	if (tasks.empty()) {
		cout << "Список задач пуст." << endl;
		return;
	}
	int taskNum = readInt("Введите номер задачи: ");

	if (taskNum < 1 || taskNum > static_cast<int>(tasks.size())) {
		cout << "Неверный номер задачи!" << endl;
		return;
	}
	Task& selected = tasks[static_cast<size_t>(taskNum - 1)];
	if (selected.subtasks.empty()) {
		selected.isDone = !selected.isDone;
		cout << "Статус задачи изменён!" << endl;
	}
	else {
		int subNum = readInt("Введите порядковый номер подзадачи (например, 1 для 1.1; или 0, чтобы отметить всю задачу): ");

		if (subNum == 0) {
			selected.isDone = !selected.isDone;
			cout << "Статус задачи изменён!" << endl;
		}
		else if (subNum >= 1 && subNum <= static_cast<int>(selected.subtasks.size())) {
			selected.subtasks[subNum - 1].isDone = !selected.subtasks[subNum - 1].isDone;
			cout << "Статус задачи изменён!" << endl;
		}
		else {
			cout << "Неверный номер подзадачи!" << endl;
		}
	}
}

void deleteTask(vector<Task>& tasks) {
	if (tasks.empty()) {
		cout << "Список задач пуст." << endl;
		return;
	}
	int taskNum = readInt("Введите номер задачи: ");

	if (taskNum < 1 || taskNum > static_cast<int>(tasks.size())) {
		cout << "Неверный номер задачи!" << endl;
		return;
	}

	Task& selected = tasks[static_cast<size_t>(taskNum - 1)];
	if (selected.subtasks.empty()) {
		tasks.erase(tasks.begin() + static_cast<size_t>(taskNum - 1));
		cout << "Задача удалена!" << endl;
	}
	else {
		int subNum = readInt("Введите порядковый номер подзадачи (например, 1 для 1.1; или 0, чтобы удалить всю задачу): ");

		if (subNum == 0) {
			tasks.erase(tasks.begin() + static_cast<size_t>(taskNum - 1));
			cout << "Задача целиком удалена!" << endl;
		}
		else if (subNum >= 1 && subNum <= static_cast<int>(selected.subtasks.size())) {
			selected.subtasks.erase(selected.subtasks.begin() + static_cast<size_t>(subNum - 1));
			cout << "Подзадача удалена!" << endl;
		}
		else {
			cout << "Неверный номер подзадачи!" << endl;
		}
	}
}

void showStats(const vector<Task>& tasks) {
	if (tasks.empty()) {
		cout << "Список задач пуст — статистика недоступна." << endl;
		return;
	}

	int totalTasks = static_cast<int>(tasks.size());
	int doneTasks = 0;
	int totalSubs = 0;
	int doneSubs = 0;

	for (size_t i = 0; i < tasks.size(); ++i) {
		if (tasks[i].isDone) {
			doneTasks++;
		}
		for (size_t j = 0; j < tasks[i].subtasks.size(); ++j) {
			totalSubs++;
			if (tasks[i].subtasks[j].isDone) {
				doneSubs++;
			}
		}
	}

	int percent = (doneTasks * 100) / totalTasks;
	cout << "\n--- Статистика за день ---" << endl;
	cout << "Главных задач выполнено: " << doneTasks << " из " << totalTasks << " (" << percent << "%)" << endl;
	if (totalSubs > 0) {
		int subPercent = (doneSubs * 100) / totalSubs;
		cout << "Подзадач выполнено: " << doneSubs << " из " << totalSubs << " (" << subPercent << "%)" << endl;
	}
}

int main() {
	setlocale(LC_ALL, "Russian");
	SetConsoleCP(1251);

	vector<Task> tasks;
	loadTasks(tasks);

	while (true) {
		printMenu();
		int choice = readInt("Выберите действие: ");

		if (choice == 0) {
			saveTasks(tasks);
			cout << "Данные сохранены. До свидания!" << endl;
			break;
		} 
		else if (choice == 1) {
			addTask(tasks);
			saveTasks(tasks);
		} 
		else if (choice == 2) {
			addSubtask(tasks);
			saveTasks(tasks);
		}
		else if (choice == 3) {
			showTasks(tasks);
		}
		else if (choice == 4) {
			toggleTaskStatus(tasks);
			saveTasks(tasks);
		}
		else if (choice == 5) {
			deleteTask(tasks);
			saveTasks(tasks);
		}
		else if (choice == 6) {
			showStats(tasks); 
		}
		else {
			cout << "Неверный пункт меню" << endl;
		}
	}
	return 0;
}